// choa.cpp
#include <bits/stdc++.h>
using namespace std;


// --- Benchmark function: Rastrigin (min at (0,0) = 0) ---
double rastrigin(const vector<double>& x) {
double A = 10.0;
double s = A * x.size();
for (double xi: x) s += (xi*xi - A * cos(2*M_PI*xi));
return s;
}




// Utility: clamp
inline double clamp(double v, double lo, double hi) {
if (v < lo) return lo;
if (v > hi) return hi;
return v;
}


struct Cheetah {
vector<double> pos;
double fitness;
};


int main(){
ios::sync_with_stdio(false);
cin.tie(nullptr);


// --- parameters ---
int population = 40;
int dims = 2; // visualization is 2D
int iterations = 200;
double xmin = -5.12, xmax = 5.12;
double p_exploit_start = 0.9; // start with strong exploitation
double p_exploit_end = 0.4; // slowly encourage exploration
unsigned seed = (unsigned)chrono::high_resolution_clock::now().time_since_epoch().count();
std::mt19937 rng(seed);
std::uniform_real_distribution<double> unif(0.0, 1.0);
std::normal_distribution<double> gauss(0.0, 1.0);

// initialize population
vector<Cheetah> pop(population);
for (int i=0;i<population;i++){
pop[i].pos.assign(dims, 0.0);
for (int d=0; d<dims; d++){
pop[i].pos[d] = xmin + unif(rng) * (xmax - xmin);
}
pop[i].fitness = rastrigin(pop[i].pos);
}



// find initial best
int best_idx = 0;
for (int i=1;i<population;i++) if (pop[i].fitness < pop[best_idx].fitness) best_idx = i;


// We'll record trajectories for visualization
struct Record { vector<pair<double,double>> pts; };
vector<Record> traj; traj.reserve(iterations);



for (int iter=0; iter<iterations; ++iter){
double tfrac = (double)iter / max(1, iterations-1);
// linearly schedule exploitation probability
double p_exploit = p_exploit_start * (1.0 - tfrac) + p_exploit_end * tfrac;


// record current population positions
traj.emplace_back(); traj.back().pts.reserve(population);
for (int i=0;i<population;i++){
traj.back().pts.emplace_back(pop[i].pos[0], pop[i].pos[1]);
}


// update each cheetah
for (int i=0;i<population;i++){
// if this cheetah is the best, apply a tiny local random tweak to explore
if (i == best_idx) {
for (int d=0; d<dims; ++d) {
double step = 0.05 * (xmax - xmin) * gauss(rng);
pop[i].pos[d] = clamp(pop[i].pos[d] + step, xmin, xmax);
}
continue;
}
double r = unif(rng);
if (r < p_exploit) {
// Exploitation: strong move toward best + small gaussian noise
for (int d=0; d<dims; ++d){
double tobest = pop[best_idx].pos[d] - pop[i].pos[d];
// fast pursuit: scale by a random factor and add gaussian
double alpha = 0.5 + 1.5 * unif(rng); // [0.5,2.0]
double noise = 0.05 * (xmax - xmin) * gauss(rng);
pop[i].pos[d] = clamp(pop[i].pos[d] + alpha * tobest + noise, xmin, xmax);
}
} else {
// Exploration: random/Levy-like jump
// Simple Lévy-like: heavy-tailed step using gaussian scaled by 1/|u|^1.5
double u = unif(rng);
double levy_scale = 0.01 * (xmax - xmin) / pow(max(1e-6, u), 1.5);
for (int d=0; d<dims; ++d){
double step = levy_scale * gauss(rng);
// occasionally do a directed random step relative to a random individual
int ridx = rng() % population;
double dir = pop[ridx].pos[d] - pop[i].pos[d];
pop[i].pos[d] = clamp(pop[i].pos[d] + 0.3 * dir + step, xmin, xmax);
}
}
}
// evaluate and update best
for (int i=0;i<population;i++){
pop[i].fitness = rastrigin(pop[i].pos);
}
for (int i=0;i<population;i++) if (pop[i].fitness < pop[best_idx].fitness) best_idx = i;


// optional: print progress
if (iter % 10 == 0) {
cerr << "iter="<<iter<<" best="<<pop[best_idx].fitness<<"\n";
}
}
// final best
cout << "Best fitness: " << pop[best_idx].fitness << "\n";
cout << "Best pos: ";
for (double v: pop[best_idx].pos) cout << v << " "; cout << "\n";


// write trajectories.json
ofstream fo("trajectories.json");
fo << "{\n \"iterations\": "<<iterations<<",\n \"population\": "<<population<<",\n \"data\": [\n";
for (int it=0; it<iterations; ++it){
fo << " { \"iter\": "<<it<<", \"pts\": [";
for (int i=0;i<population;i++){
fo << "{" << "\"x\": "<<traj[it].pts[i].first << ", \"y\": "<<traj[it].pts[i].second << "}";
if (i+1<population) fo << ", ";
}
fo << "] }";
if (it+1<iterations) fo << ",\n";
else fo << "\n";
}
fo << " ]\n}\n";
fo.close();


cerr << "Wrote trajectories.json (use the HTML visualizer to view)\n";
return 0;
}
// End of choa.cpp