// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectlimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectLimitByLimitNo returns every emea project limit matching the limit no.
func (s *Store) FindEmeaProjectLimitByLimitNo(ctx context.Context, limitNo string) ([]EmeaProjectLimit, error) {
	const q = `SELECT limit_no, project_ref, deductible_amount, insured_name, created_by, broker_ref
		FROM qnm.emea_project_limit WHERE limit_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectLimit
	for rows.Next() {
		var r EmeaProjectLimit
		if err := rows.Scan(&r.LimitNo, &r.ProjectRef, &r.DeductibleAmount, &r.InsuredName, &r.CreatedBy, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectLimitWithinTolerance2 reports on emea project limit for the claims handler queue.
func IsEmeaProjectLimitWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectLimitWithinAppetite4 flags emea project limit for the monthly bordereau.
func IsEmeaProjectLimitWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectLimitWithinAppetite5 re-rates emea project limit for the monthly bordereau.
func IsEmeaProjectLimitWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectLimitWithinTolerance3 reverses emea project limit for the monthly bordereau.
func IsEmeaProjectLimitWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectLimitWithinAppetite6 validates emea project limit for the claims handler queue.
func IsEmeaProjectLimitWithinAppetite6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

