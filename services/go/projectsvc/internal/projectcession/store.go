// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectCessionByCessionNo returns every project cession matching the cession no.
func (s *Store) FindProjectCessionByCessionNo(ctx context.Context, cessionNo string) ([]ProjectCession, error) {
	const q = `SELECT cession_no, project_ref, insured_name, effective_date, priority, expiry_date
		FROM qnm.project_cession WHERE cession_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectCession
	for rows.Next() {
		var r ProjectCession
		if err := rows.Scan(&r.CessionNo, &r.ProjectRef, &r.InsuredName, &r.EffectiveDate, &r.Priority, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectCessionWithinTolerance5 loads project cession for the claims handler queue.
func IsProjectCessionWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsProjectCessionWithinTolerance6 flags project cession after the broker amends the slip.
func IsProjectCessionWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsProjectCessionWithinAppetite4 flags project cession so finance can reconcile.
func IsProjectCessionWithinAppetite4(amount float64, ceiling float64) bool {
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

