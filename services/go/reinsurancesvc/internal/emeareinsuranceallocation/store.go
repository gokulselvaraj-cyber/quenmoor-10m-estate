// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceAllocationByAllocationNo returns every emea reinsurance allocation matching the allocation no.
func (s *Store) FindEmeaReinsuranceAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]EmeaReinsuranceAllocation, error) {
	const q = `SELECT allocation_no, reinsurance_ref, treaty_ref, created_by, currency_code, sum_insured
		FROM qnm.emea_reinsurance_allocation WHERE allocation_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAllocation
	for rows.Next() {
		var r EmeaReinsuranceAllocation
		if err := rows.Scan(&r.AllocationNo, &r.ReinsuranceRef, &r.TreatyRef, &r.CreatedBy, &r.CurrencyCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceAllocationWithinTolerance5 flags emea reinsurance allocation when the surveyor report arrives.
func IsEmeaReinsuranceAllocationWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceAllocationByAllocationNo2 returns every emea reinsurance allocation matching the allocation no.
func (s *Store) FindEmeaReinsuranceAllocationByAllocationNo2(ctx context.Context, allocationNo string) ([]EmeaReinsuranceAllocation, error) {
	const q = `SELECT allocation_no, reinsurance_ref, treaty_ref, created_by, currency_code, sum_insured
		FROM qnm.emea_reinsurance_allocation WHERE allocation_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAllocationByAllocationNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAllocation
	for rows.Next() {
		var r EmeaReinsuranceAllocation
		if err := rows.Scan(&r.AllocationNo, &r.ReinsuranceRef, &r.TreatyRef, &r.CreatedBy, &r.CurrencyCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

