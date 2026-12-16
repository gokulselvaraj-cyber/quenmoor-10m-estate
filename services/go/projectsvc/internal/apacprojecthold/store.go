// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojecthold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac project hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacProjectHoldByHoldNo returns every apac project hold matching the hold no.
func (s *Store) FindApacProjectHoldByHoldNo(ctx context.Context, holdNo string) ([]ApacProjectHold, error) {
	const q = `SELECT hold_no, project_ref, created_ts, vessel_name, line_count, cargo_class
		FROM qnm.apac_project_hold WHERE hold_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectHold
	for rows.Next() {
		var r ApacProjectHold
		if err := rows.Scan(&r.HoldNo, &r.ProjectRef, &r.CreatedTs, &r.VesselName, &r.LineCount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectHoldWithinLimit3 loads apac project hold for the monthly bordereau.
func IsApacProjectHoldWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacProjectHoldWithinLimit4 enriches apac project hold when the surveyor report arrives.
func IsApacProjectHoldWithinLimit4(amount float64, ceiling float64) bool {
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

