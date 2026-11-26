//#include<cstdio>
//#include<vector>
//using namespace std;
//
//struct Tracer {
//	vector<int> data;
//	Tracer() { puts(" Tracer ctor"); }
//	~Tracer() { puts("Tracer dtor"); }
//};
//
//class Handle {
//public:
//	Handle() : h_(std::fopen("tmp_raii.txt", "w")) {
//		std::puts("  Handle ctor"); 
//	}
//	~Handle() { std::fclose(h_); std::puts("  Handle dtor (fclose)"); }
//	Handle(const Handle&) = delete;
//	Handle& operator=(const Handle&) = delete;
//private:
//	FILE* h_;
//};
//
//int main() {
//	std::puts("A: Tracer in its own scope");
//	{ Tracer t; }
//	std::puts("A end");
//	std::puts("B: Tracer copied");
//	{ Tracer a; Tracer b = a; }
//	std::puts("B end");
//	std::puts("C: Handle");
//	{ Handle h; }
//	std::puts("C end");
//	return 0;
//}