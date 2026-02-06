
const ll N = 2e5 + 1;
ll arr[N];
ll seg[4*N];

class SegmentTree{
public:	
	map <int, int> indexing;
	
	void build(int ind, int low, int high){
		if(low==high){
			seg[ind] = arr[low];
			indexing[low] = ind;
			return;
		}

		int mid = (low + high)/2;
		build(2*ind + 1, low, mid);
		build(2*ind + 2, mid+1, high);
		seg[ind] = seg[2*ind + 1] + seg[2*ind + 2];
		return;
	}

	void update(int ind, int val){
		int seg_ind = indexing[ind];
		seg[seg_ind] = val;
		while(seg_ind > 0){
			seg_ind = (seg_ind - 1)/2;
			seg[seg_ind] = seg[seg_ind*2 + 1] + seg[seg_ind*2 + 2];
		}
	}

	bool update_slow(int ind, int low, int high, int target, int val){
		if(low==high) if(low!=target) return false; seg[ind] = val; return true;
		int mid = (low + high)/2;
		if(update_slow(2*ind+1, low, mid, target, val)) seg[ind] = seg[2*ind+1] + seg[2*ind+2]; return true;
		if(update_slow(2*ind+2, mid+1, high, target, val)) seg[ind] = seg[2*ind+1] + seg[2*ind+2]; return true;
		return false;
	}

	ll query(int ind, int low, int high, int l, int r){
		if(low >= l && high <= r){
			return seg[ind];
		}
		if(high < l || low > r){
			return 0;
		}

		int mid = (low + high)/2;
		return query(2*ind+1, low, mid, l, r) + query(2*ind + 2, mid + 1, high, l, r);
	}
};