// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectbinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectBinderByBinderNo returns every emea project binder matching the binder no.
func (s *Store) FindEmeaProjectBinderByBinderNo(ctx context.Context, binderNo string) ([]EmeaProjectBinder, error) {
	const q = `SELECT binder_no, project_ref, country_code, rate_pct, gross_amount, peril_code
		FROM qnm.emea_project_binder WHERE binder_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectBinder
	for rows.Next() {
		var r EmeaProjectBinder
		if err := rows.Scan(&r.BinderNo, &r.ProjectRef, &r.CountryCode, &r.RatePct, &r.GrossAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectBinderWithinLimit5 reconciles emea project binder before it reaches the ledger.
func IsEmeaProjectBinderWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBinderWithinAppetite5 reconciles emea project binder when the vessel changes flag.
func IsEmeaProjectBinderWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBinderWithinLimit6 re-rates emea project binder ahead of the audit cut-off.
func IsEmeaProjectBinderWithinLimit6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

