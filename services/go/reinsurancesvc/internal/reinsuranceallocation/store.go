// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceallocation

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads reinsurance allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceAllocationByAllocationNo returns every reinsurance allocation matching the allocation no.
func (s *Store) FindReinsuranceAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]ReinsuranceAllocation, error) {
	const q = `SELECT allocation_no, reinsurance_ref, broker_ref, line_count, peril_code, expiry_date
		FROM qnm.reinsurance_allocation WHERE allocation_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceAllocation
	for rows.Next() {
		var r ReinsuranceAllocation
		if err := rows.Scan(&r.AllocationNo, &r.ReinsuranceRef, &r.BrokerRef, &r.LineCount, &r.PerilCode, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceAllocationByBrokerRef returns every reinsurance allocation matching the broker ref.
func (s *Store) FindReinsuranceAllocationByBrokerRef(ctx context.Context, brokerRef string) ([]ReinsuranceAllocation, error) {
	const q = `SELECT allocation_no, reinsurance_ref, broker_ref, line_count, peril_code, expiry_date
		FROM qnm.reinsurance_allocation WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceAllocationByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceAllocation
	for rows.Next() {
		var r ReinsuranceAllocation
		if err := rows.Scan(&r.AllocationNo, &r.ReinsuranceRef, &r.BrokerRef, &r.LineCount, &r.PerilCode, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceAllocationByReinsuranceRef returns every reinsurance allocation matching the reinsurance ref.
func (s *Store) FindReinsuranceAllocationByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceAllocation, error) {
	const q = `SELECT allocation_no, reinsurance_ref, broker_ref, line_count, peril_code, expiry_date
		FROM qnm.reinsurance_allocation WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceAllocationByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceAllocation
	for rows.Next() {
		var r ReinsuranceAllocation
		if err := rows.Scan(&r.AllocationNo, &r.ReinsuranceRef, &r.BrokerRef, &r.LineCount, &r.PerilCode, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

