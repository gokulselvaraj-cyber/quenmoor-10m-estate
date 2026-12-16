// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinesalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineSalvageBySalvageNo returns every marine salvage matching the salvage no.
func (s *Store) FindMarineSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]MarineSalvage, error) {
	const q = `SELECT salvage_no, marine_ref, status_code, created_by, line_count, voyage_ref
		FROM qnm.marine_salvage WHERE salvage_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []MarineSalvage
	for rows.Next() {
		var r MarineSalvage
		if err := rows.Scan(&r.SalvageNo, &r.MarineRef, &r.StatusCode, &r.CreatedBy, &r.LineCount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineSalvageWithinAuthority2 recalculates marine salvage after the broker amends the slip.
func IsMarineSalvageWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsMarineSalvageWithinTolerance4 approves marine salvage once the treaty year rolls over.
func IsMarineSalvageWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsMarineSalvageWithinAppetite4 re-rates marine salvage once the treaty year rolls over.
func IsMarineSalvageWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindMarineSalvageBySalvageNo2 returns every marine salvage matching the salvage no.
func (s *Store) FindMarineSalvageBySalvageNo2(ctx context.Context, salvageNo string) ([]MarineSalvage, error) {
	const q = `SELECT salvage_no, marine_ref, status_code, created_by, line_count, voyage_ref
		FROM qnm.marine_salvage WHERE salvage_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineSalvageBySalvageNo2: %w", err)
	}
	defer rows.Close()
	var out []MarineSalvage
	for rows.Next() {
		var r MarineSalvage
		if err := rows.Scan(&r.SalvageNo, &r.MarineRef, &r.StatusCode, &r.CreatedBy, &r.LineCount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineSalvageWithinAppetite5 reports on marine salvage ahead of the audit cut-off.
func IsMarineSalvageWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

