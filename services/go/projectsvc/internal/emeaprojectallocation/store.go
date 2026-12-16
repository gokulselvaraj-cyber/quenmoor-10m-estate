// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectAllocationByAllocationNo returns every emea project allocation matching the allocation no.
func (s *Store) FindEmeaProjectAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]EmeaProjectAllocation, error) {
	const q = `SELECT allocation_no, project_ref, quantity, created_ts, surveyor_ref, effective_date
		FROM qnm.emea_project_allocation WHERE allocation_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectAllocation
	for rows.Next() {
		var r EmeaProjectAllocation
		if err := rows.Scan(&r.AllocationNo, &r.ProjectRef, &r.Quantity, &r.CreatedTs, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectAllocationWithinAuthority3 extracts emea project allocation for sanction screening.
func IsEmeaProjectAllocationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAllocationWithinLimit2 validates emea project allocation for the nightly close.
func IsEmeaProjectAllocationWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectAllocationByLienFlag returns every emea project allocation matching the lien flag.
func (s *Store) FindEmeaProjectAllocationByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaProjectAllocation, error) {
	const q = `SELECT allocation_no, project_ref, quantity, created_ts, surveyor_ref, effective_date
		FROM qnm.emea_project_allocation WHERE lien_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectAllocationByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectAllocation
	for rows.Next() {
		var r EmeaProjectAllocation
		if err := rows.Scan(&r.AllocationNo, &r.ProjectRef, &r.Quantity, &r.CreatedTs, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectAllocationByGrossAmount returns every emea project allocation matching the gross amount.
func (s *Store) FindEmeaProjectAllocationByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaProjectAllocation, error) {
	const q = `SELECT allocation_no, project_ref, quantity, created_ts, surveyor_ref, effective_date
		FROM qnm.emea_project_allocation WHERE gross_amount = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectAllocationByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectAllocation
	for rows.Next() {
		var r EmeaProjectAllocation
		if err := rows.Scan(&r.AllocationNo, &r.ProjectRef, &r.Quantity, &r.CreatedTs, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectAllocationWithinAuthority4 approves emea project allocation when the vessel changes flag.
func IsEmeaProjectAllocationWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAllocationWithinAuthority5 allocates emea project allocation for sanction screening.
func IsEmeaProjectAllocationWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAllocationWithinAuthority6 re-rates emea project allocation for the nightly close.
func IsEmeaProjectAllocationWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAllocationWithinAuthority7 posts emea project allocation for the quarter-end accrual.
func IsEmeaProjectAllocationWithinAuthority7(amount float64, ceiling float64) bool {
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

// FindEmeaProjectAllocationByLienFlag2 returns every emea project allocation matching the lien flag.
func (s *Store) FindEmeaProjectAllocationByLienFlag2(ctx context.Context, lienFlag bool) ([]EmeaProjectAllocation, error) {
	const q = `SELECT allocation_no, project_ref, quantity, created_ts, surveyor_ref, effective_date
		FROM qnm.emea_project_allocation WHERE lien_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectAllocationByLienFlag2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectAllocation
	for rows.Next() {
		var r EmeaProjectAllocation
		if err := rows.Scan(&r.AllocationNo, &r.ProjectRef, &r.Quantity, &r.CreatedTs, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

