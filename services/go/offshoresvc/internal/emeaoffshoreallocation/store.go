// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreallocation

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea offshore allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreAllocationByAllocationNo returns every emea offshore allocation matching the allocation no.
func (s *Store) FindEmeaOffshoreAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]EmeaOffshoreAllocation, error) {
	const q = `SELECT allocation_no, offshore_ref, deductible_amount, expiry_date, approved_flag, country_code
		FROM qnm.emea_offshore_allocation WHERE allocation_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreAllocation
	for rows.Next() {
		var r EmeaOffshoreAllocation
		if err := rows.Scan(&r.AllocationNo, &r.OffshoreRef, &r.DeductibleAmount, &r.ExpiryDate, &r.ApprovedFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreAllocationByCancelledFlag returns every emea offshore allocation matching the cancelled flag.
func (s *Store) FindEmeaOffshoreAllocationByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaOffshoreAllocation, error) {
	const q = `SELECT allocation_no, offshore_ref, deductible_amount, expiry_date, approved_flag, country_code
		FROM qnm.emea_offshore_allocation WHERE cancelled_flag = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreAllocationByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreAllocation
	for rows.Next() {
		var r EmeaOffshoreAllocation
		if err := rows.Scan(&r.AllocationNo, &r.OffshoreRef, &r.DeductibleAmount, &r.ExpiryDate, &r.ApprovedFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

