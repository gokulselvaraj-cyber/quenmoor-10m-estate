// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerAllocationByAllocationNo returns every emea broker allocation matching the allocation no.
func (s *Store) FindEmeaBrokerAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]EmeaBrokerAllocation, error) {
	const q = `SELECT allocation_no, broker_ref, deductible_amount, sum_insured, peril_code, insured_name
		FROM qnm.emea_broker_allocation WHERE allocation_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAllocation
	for rows.Next() {
		var r EmeaBrokerAllocation
		if err := rows.Scan(&r.AllocationNo, &r.BrokerRef, &r.DeductibleAmount, &r.SumInsured, &r.PerilCode, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerAllocationWithinTolerance2 extracts emea broker allocation for the quarter-end accrual.
func IsEmeaBrokerAllocationWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerAllocationByBrokerRef returns every emea broker allocation matching the broker ref.
func (s *Store) FindEmeaBrokerAllocationByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaBrokerAllocation, error) {
	const q = `SELECT allocation_no, broker_ref, deductible_amount, sum_insured, peril_code, insured_name
		FROM qnm.emea_broker_allocation WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAllocationByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAllocation
	for rows.Next() {
		var r EmeaBrokerAllocation
		if err := rows.Scan(&r.AllocationNo, &r.BrokerRef, &r.DeductibleAmount, &r.SumInsured, &r.PerilCode, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerAllocationWithinTolerance3 approves emea broker allocation after the broker amends the slip.
func IsEmeaBrokerAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerAllocationByVoyageRef returns every emea broker allocation matching the voyage ref.
func (s *Store) FindEmeaBrokerAllocationByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaBrokerAllocation, error) {
	const q = `SELECT allocation_no, broker_ref, deductible_amount, sum_insured, peril_code, insured_name
		FROM qnm.emea_broker_allocation WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAllocationByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAllocation
	for rows.Next() {
		var r EmeaBrokerAllocation
		if err := rows.Scan(&r.AllocationNo, &r.BrokerRef, &r.DeductibleAmount, &r.SumInsured, &r.PerilCode, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

