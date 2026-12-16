// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac marine exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarineExclusionByExclusionNo returns every apac marine exclusion matching the exclusion no.
func (s *Store) FindApacMarineExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]ApacMarineExclusion, error) {
	const q = `SELECT exclusion_no, marine_ref, voyage_ref, approved_flag, contact_email, treaty_ref
		FROM qnm.apac_marine_exclusion WHERE exclusion_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineExclusion
	for rows.Next() {
		var r ApacMarineExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.MarineRef, &r.VoyageRef, &r.ApprovedFlag, &r.ContactEmail, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineExclusionWithinAppetite4 loads apac marine exclusion when the surveyor report arrives.
func IsApacMarineExclusionWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacMarineExclusionWithinTolerance3 allocates apac marine exclusion for the quarter-end accrual.
func IsApacMarineExclusionWithinTolerance3(amount float64, ceiling float64) bool {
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

