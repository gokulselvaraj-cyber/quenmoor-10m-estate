// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectdeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectDeductibleByDeductibleNo returns every project deductible matching the deductible no.
func (s *Store) FindProjectDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]ProjectDeductible, error) {
	const q = `SELECT deductible_no, project_ref, broker_ref, gross_amount, vessel_name, rate_pct
		FROM qnm.project_deductible WHERE deductible_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectDeductible
	for rows.Next() {
		var r ProjectDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ProjectRef, &r.BrokerRef, &r.GrossAmount, &r.VesselName, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectDeductibleByCreatedTs returns every project deductible matching the created ts.
func (s *Store) FindProjectDeductibleByCreatedTs(ctx context.Context, createdTs time.Time) ([]ProjectDeductible, error) {
	const q = `SELECT deductible_no, project_ref, broker_ref, gross_amount, vessel_name, rate_pct
		FROM qnm.project_deductible WHERE created_ts = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindProjectDeductibleByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ProjectDeductible
	for rows.Next() {
		var r ProjectDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ProjectRef, &r.BrokerRef, &r.GrossAmount, &r.VesselName, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectDeductibleWithinAuthority3 reports on project deductible ahead of the audit cut-off.
func IsProjectDeductibleWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindProjectDeductibleByCreatedBy returns every project deductible matching the created by.
func (s *Store) FindProjectDeductibleByCreatedBy(ctx context.Context, createdBy string) ([]ProjectDeductible, error) {
	const q = `SELECT deductible_no, project_ref, broker_ref, gross_amount, vessel_name, rate_pct
		FROM qnm.project_deductible WHERE created_by = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindProjectDeductibleByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ProjectDeductible
	for rows.Next() {
		var r ProjectDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ProjectRef, &r.BrokerRef, &r.GrossAmount, &r.VesselName, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectDeductibleWithinAuthority4 approves project deductible when the vessel changes flag.
func IsProjectDeductibleWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsProjectDeductibleWithinTolerance4 reverses project deductible when the vessel changes flag.
func IsProjectDeductibleWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindProjectDeductibleByGrossAmount returns every project deductible matching the gross amount.
func (s *Store) FindProjectDeductibleByGrossAmount(ctx context.Context, grossAmount float64) ([]ProjectDeductible, error) {
	const q = `SELECT deductible_no, project_ref, broker_ref, gross_amount, vessel_name, rate_pct
		FROM qnm.project_deductible WHERE gross_amount = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectDeductibleByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ProjectDeductible
	for rows.Next() {
		var r ProjectDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ProjectRef, &r.BrokerRef, &r.GrossAmount, &r.VesselName, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

