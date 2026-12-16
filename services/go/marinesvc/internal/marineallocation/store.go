// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineallocation

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads marine allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineAllocationByAllocationNo returns every marine allocation matching the allocation no.
func (s *Store) FindMarineAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]MarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, status_code, gross_amount, cancelled_flag, surveyor_ref
		FROM qnm.marine_allocation WHERE allocation_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []MarineAllocation
	for rows.Next() {
		var r MarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.StatusCode, &r.GrossAmount, &r.CancelledFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineAllocationByVesselName returns every marine allocation matching the vessel name.
func (s *Store) FindMarineAllocationByVesselName(ctx context.Context, vesselName string) ([]MarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, status_code, gross_amount, cancelled_flag, surveyor_ref
		FROM qnm.marine_allocation WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAllocationByVesselName: %w", err)
	}
	defer rows.Close()
	var out []MarineAllocation
	for rows.Next() {
		var r MarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.StatusCode, &r.GrossAmount, &r.CancelledFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineAllocationByGrossAmount returns every marine allocation matching the gross amount.
func (s *Store) FindMarineAllocationByGrossAmount(ctx context.Context, grossAmount float64) ([]MarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, status_code, gross_amount, cancelled_flag, surveyor_ref
		FROM qnm.marine_allocation WHERE gross_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAllocationByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineAllocation
	for rows.Next() {
		var r MarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.StatusCode, &r.GrossAmount, &r.CancelledFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineAllocationByVesselName2 returns every marine allocation matching the vessel name.
func (s *Store) FindMarineAllocationByVesselName2(ctx context.Context, vesselName string) ([]MarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, status_code, gross_amount, cancelled_flag, surveyor_ref
		FROM qnm.marine_allocation WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAllocationByVesselName2: %w", err)
	}
	defer rows.Close()
	var out []MarineAllocation
	for rows.Next() {
		var r MarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.StatusCode, &r.GrossAmount, &r.CancelledFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineAllocationBySurveyorRef returns every marine allocation matching the surveyor ref.
func (s *Store) FindMarineAllocationBySurveyorRef(ctx context.Context, surveyorRef string) ([]MarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, status_code, gross_amount, cancelled_flag, surveyor_ref
		FROM qnm.marine_allocation WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAllocationBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []MarineAllocation
	for rows.Next() {
		var r MarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.StatusCode, &r.GrossAmount, &r.CancelledFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineAllocationByVesselName3 returns every marine allocation matching the vessel name.
func (s *Store) FindMarineAllocationByVesselName3(ctx context.Context, vesselName string) ([]MarineAllocation, error) {
	const q = `SELECT allocation_no, marine_ref, status_code, gross_amount, cancelled_flag, surveyor_ref
		FROM qnm.marine_allocation WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAllocationByVesselName3: %w", err)
	}
	defer rows.Close()
	var out []MarineAllocation
	for rows.Next() {
		var r MarineAllocation
		if err := rows.Scan(&r.AllocationNo, &r.MarineRef, &r.StatusCode, &r.GrossAmount, &r.CancelledFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

