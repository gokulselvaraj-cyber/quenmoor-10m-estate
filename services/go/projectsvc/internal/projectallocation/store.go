// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectAllocationByAllocationNo returns every project allocation matching the allocation no.
func (s *Store) FindProjectAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]ProjectAllocation, error) {
	const q = `SELECT allocation_no, project_ref, updated_ts, lien_flag, deductible_amount, broker_ref
		FROM qnm.project_allocation WHERE allocation_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectAllocation
	for rows.Next() {
		var r ProjectAllocation
		if err := rows.Scan(&r.AllocationNo, &r.ProjectRef, &r.UpdatedTs, &r.LienFlag, &r.DeductibleAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectAllocationWithinTolerance3 posts project allocation for the claims handler queue.
func IsProjectAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindProjectAllocationByPortOfDischarge returns every project allocation matching the port of discharge.
func (s *Store) FindProjectAllocationByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ProjectAllocation, error) {
	const q = `SELECT allocation_no, project_ref, updated_ts, lien_flag, deductible_amount, broker_ref
		FROM qnm.project_allocation WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindProjectAllocationByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ProjectAllocation
	for rows.Next() {
		var r ProjectAllocation
		if err := rows.Scan(&r.AllocationNo, &r.ProjectRef, &r.UpdatedTs, &r.LienFlag, &r.DeductibleAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

