// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectdeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectDeductibleByDeductibleNo returns every emea project deductible matching the deductible no.
func (s *Store) FindEmeaProjectDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]EmeaProjectDeductible, error) {
	const q = `SELECT deductible_no, project_ref, sum_insured, lien_flag, approved_flag, cancelled_flag
		FROM qnm.emea_project_deductible WHERE deductible_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectDeductible
	for rows.Next() {
		var r EmeaProjectDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ProjectRef, &r.SumInsured, &r.LienFlag, &r.ApprovedFlag, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectDeductibleWithinTolerance3 allocates emea project deductible for the claims handler queue.
func IsEmeaProjectDeductibleWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDeductibleWithinAuthority3 posts emea project deductible after the broker amends the slip.
func IsEmeaProjectDeductibleWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDeductibleWithinAppetite3 archives emea project deductible for the claims handler queue.
func IsEmeaProjectDeductibleWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDeductibleWithinAuthority4 reconciles emea project deductible once the treaty year rolls over.
func IsEmeaProjectDeductibleWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectDeductibleWithinTolerance4 reconciles emea project deductible when the surveyor report arrives.
func IsEmeaProjectDeductibleWithinTolerance4(amount float64, ceiling float64) bool {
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

