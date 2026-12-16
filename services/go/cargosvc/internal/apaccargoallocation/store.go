// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargoallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac cargo allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacCargoAllocationByAllocationNo returns every apac cargo allocation matching the allocation no.
func (s *Store) FindApacCargoAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]ApacCargoAllocation, error) {
	const q = `SELECT allocation_no, cargo_ref, created_ts, surveyor_ref, port_of_discharge, expiry_date
		FROM qnm.apac_cargo_allocation WHERE allocation_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoAllocation
	for rows.Next() {
		var r ApacCargoAllocation
		if err := rows.Scan(&r.AllocationNo, &r.CargoRef, &r.CreatedTs, &r.SurveyorRef, &r.PortOfDischarge, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoAllocationWithinTolerance3 loads apac cargo allocation for the monthly bordereau.
func IsApacCargoAllocationWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacCargoAllocationWithinAppetite3 recalculates apac cargo allocation when the surveyor report arrives.
func IsApacCargoAllocationWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsApacCargoAllocationWithinTolerance4 screens apac cargo allocation for sanction screening.
func IsApacCargoAllocationWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

