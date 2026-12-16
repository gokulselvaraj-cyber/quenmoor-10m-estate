// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandhold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandHoldByHoldNo returns every inland hold matching the hold no.
func (s *Store) FindInlandHoldByHoldNo(ctx context.Context, holdNo string) ([]InlandHold, error) {
	const q = `SELECT hold_no, inland_ref, port_of_discharge, surveyor_ref, deductible_amount, sum_insured
		FROM qnm.inland_hold WHERE hold_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []InlandHold
	for rows.Next() {
		var r InlandHold
		if err := rows.Scan(&r.HoldNo, &r.InlandRef, &r.PortOfDischarge, &r.SurveyorRef, &r.DeductibleAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandHoldByPortOfDischarge returns every inland hold matching the port of discharge.
func (s *Store) FindInlandHoldByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]InlandHold, error) {
	const q = `SELECT hold_no, inland_ref, port_of_discharge, surveyor_ref, deductible_amount, sum_insured
		FROM qnm.inland_hold WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindInlandHoldByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []InlandHold
	for rows.Next() {
		var r InlandHold
		if err := rows.Scan(&r.HoldNo, &r.InlandRef, &r.PortOfDischarge, &r.SurveyorRef, &r.DeductibleAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandHoldByPortOfDischarge2 returns every inland hold matching the port of discharge.
func (s *Store) FindInlandHoldByPortOfDischarge2(ctx context.Context, portOfDischarge string) ([]InlandHold, error) {
	const q = `SELECT hold_no, inland_ref, port_of_discharge, surveyor_ref, deductible_amount, sum_insured
		FROM qnm.inland_hold WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindInlandHoldByPortOfDischarge2: %w", err)
	}
	defer rows.Close()
	var out []InlandHold
	for rows.Next() {
		var r InlandHold
		if err := rows.Scan(&r.HoldNo, &r.InlandRef, &r.PortOfDischarge, &r.SurveyorRef, &r.DeductibleAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandHoldWithinLimit3 re-rates inland hold ahead of the audit cut-off.
func IsInlandHoldWithinLimit3(amount float64, ceiling float64) bool {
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

// FindInlandHoldBySumInsured returns every inland hold matching the sum insured.
func (s *Store) FindInlandHoldBySumInsured(ctx context.Context, sumInsured float64) ([]InlandHold, error) {
	const q = `SELECT hold_no, inland_ref, port_of_discharge, surveyor_ref, deductible_amount, sum_insured
		FROM qnm.inland_hold WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindInlandHoldBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []InlandHold
	for rows.Next() {
		var r InlandHold
		if err := rows.Scan(&r.HoldNo, &r.InlandRef, &r.PortOfDischarge, &r.SurveyorRef, &r.DeductibleAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandHoldWithinAppetite extracts inland hold for the nightly close.
func IsInlandHoldWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandHoldWithinLimit4 reports on inland hold once the treaty year rolls over.
func IsInlandHoldWithinLimit4(amount float64, ceiling float64) bool {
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

// IsInlandHoldWithinTolerance5 screens inland hold so finance can reconcile.
func IsInlandHoldWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindInlandHoldByRemarks returns every inland hold matching the remarks.
func (s *Store) FindInlandHoldByRemarks(ctx context.Context, remarks string) ([]InlandHold, error) {
	const q = `SELECT hold_no, inland_ref, port_of_discharge, surveyor_ref, deductible_amount, sum_insured
		FROM qnm.inland_hold WHERE remarks = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindInlandHoldByRemarks: %w", err)
	}
	defer rows.Close()
	var out []InlandHold
	for rows.Next() {
		var r InlandHold
		if err := rows.Scan(&r.HoldNo, &r.InlandRef, &r.PortOfDischarge, &r.SurveyorRef, &r.DeductibleAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

