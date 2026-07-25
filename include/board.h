#pragma once

// built-in
#include <vector>

// defined
#include "types.h"

using namespace std;

class CHESS_BOARD {
	vector<vector<BOARD_STATE>> BOARD = {
		{Br.get(), Bk.get(), Bb.get(), Bq.get(), BK.get(), Bb.get(), Bk.get(), Br.get()},
		{Bp.get(), Bp.get(), Bp.get(), Bp.get(), Bp.get(), Bp.get(), Bp.get(), Bp.get()},
		{e.get(), e.get(), e.get(), e.get(), e.get(), e.get(), e.get(), e.get(),},
		{e.get(), e.get(), e.get(), e.get(), e.get(), e.get(), e.get(), e.get(),},
		{e.get(), e.get(), e.get(), e.get(), e.get(), e.get(), e.get(), e.get(),},
		{e.get(), e.get(), e.get(), e.get(), e.get(), e.get(), e.get(), e.get(),},
		{Wp.get(), Wp.get(), Wp.get(), Wp.get(), Wp.get(), Wp.get(), Wp.get(), Wp.get()},
		{Wr.get(), Wk.get(), Wb.get(), Wq.get(), WK.get(), Wb.get(), Wk.get(), Wr.get()}
	};
};