// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarinedepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac marine depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarineDepotByDepotNo returns every apac marine depot matching the depot no.
func (s *Store) FindApacMarineDepotByDepotNo(ctx context.Context, depotNo string) ([]ApacMarineDepot, error) {
	const q = `SELECT depot_no, marine_ref, reserve_amount, line_count, cancelled_flag, priority
		FROM qnm.apac_marine_depot WHERE depot_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineDepot
	for rows.Next() {
		var r ApacMarineDepot
		if err := rows.Scan(&r.DepotNo, &r.MarineRef, &r.ReserveAmount, &r.LineCount, &r.CancelledFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineDepotWithinTolerance2 approves apac marine depot once the treaty year rolls over.
func IsApacMarineDepotWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacMarineDepotWithinAppetite3 flags apac marine depot ahead of the audit cut-off.
func IsApacMarineDepotWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacMarineDepotWithinAuthority loads apac marine depot before it reaches the ledger.
func IsApacMarineDepotWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacMarineDepotWithinTolerance3 loads apac marine depot before it reaches the ledger.
func IsApacMarineDepotWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindApacMarineDepotByLineCount returns every apac marine depot matching the line count.
func (s *Store) FindApacMarineDepotByLineCount(ctx context.Context, lineCount int) ([]ApacMarineDepot, error) {
	const q = `SELECT depot_no, marine_ref, reserve_amount, line_count, cancelled_flag, priority
		FROM qnm.apac_marine_depot WHERE line_count = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineDepotByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineDepot
	for rows.Next() {
		var r ApacMarineDepot
		if err := rows.Scan(&r.DepotNo, &r.MarineRef, &r.ReserveAmount, &r.LineCount, &r.CancelledFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineDepotWithinAuthority2 extracts apac marine depot for the nightly close.
func IsApacMarineDepotWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

