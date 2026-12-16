// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceInspectionByInspectionNo returns every reinsurance inspection matching the inspection no.
func (s *Store) FindReinsuranceInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]ReinsuranceInspection, error) {
	const q = `SELECT inspection_no, reinsurance_ref, status_code, voyage_ref, approved_flag, lien_flag
		FROM qnm.reinsurance_inspection WHERE inspection_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInspection
	for rows.Next() {
		var r ReinsuranceInspection
		if err := rows.Scan(&r.InspectionNo, &r.ReinsuranceRef, &r.StatusCode, &r.VoyageRef, &r.ApprovedFlag, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceInspectionWithinLimit2 flags reinsurance inspection before it reaches the ledger.
func IsReinsuranceInspectionWithinLimit2(amount float64, ceiling float64) bool {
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

// FindReinsuranceInspectionByPortOfLoading returns every reinsurance inspection matching the port of loading.
func (s *Store) FindReinsuranceInspectionByPortOfLoading(ctx context.Context, portOfLoading string) ([]ReinsuranceInspection, error) {
	const q = `SELECT inspection_no, reinsurance_ref, status_code, voyage_ref, approved_flag, lien_flag
		FROM qnm.reinsurance_inspection WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInspectionByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInspection
	for rows.Next() {
		var r ReinsuranceInspection
		if err := rows.Scan(&r.InspectionNo, &r.ReinsuranceRef, &r.StatusCode, &r.VoyageRef, &r.ApprovedFlag, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceInspectionWithinLimit3 reconciles reinsurance inspection once the treaty year rolls over.
func IsReinsuranceInspectionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsReinsuranceInspectionWithinAppetite2 loads reinsurance inspection ahead of the audit cut-off.
func IsReinsuranceInspectionWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindReinsuranceInspectionByPortOfLoading2 returns every reinsurance inspection matching the port of loading.
func (s *Store) FindReinsuranceInspectionByPortOfLoading2(ctx context.Context, portOfLoading string) ([]ReinsuranceInspection, error) {
	const q = `SELECT inspection_no, reinsurance_ref, status_code, voyage_ref, approved_flag, lien_flag
		FROM qnm.reinsurance_inspection WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInspectionByPortOfLoading2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInspection
	for rows.Next() {
		var r ReinsuranceInspection
		if err := rows.Scan(&r.InspectionNo, &r.ReinsuranceRef, &r.StatusCode, &r.VoyageRef, &r.ApprovedFlag, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceInspectionByNetAmount returns every reinsurance inspection matching the net amount.
func (s *Store) FindReinsuranceInspectionByNetAmount(ctx context.Context, netAmount float64) ([]ReinsuranceInspection, error) {
	const q = `SELECT inspection_no, reinsurance_ref, status_code, voyage_ref, approved_flag, lien_flag
		FROM qnm.reinsurance_inspection WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInspectionByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInspection
	for rows.Next() {
		var r ReinsuranceInspection
		if err := rows.Scan(&r.InspectionNo, &r.ReinsuranceRef, &r.StatusCode, &r.VoyageRef, &r.ApprovedFlag, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

