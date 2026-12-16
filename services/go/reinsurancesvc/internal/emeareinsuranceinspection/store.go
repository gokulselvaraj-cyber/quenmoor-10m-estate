// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceInspectionByInspectionNo returns every emea reinsurance inspection matching the inspection no.
func (s *Store) FindEmeaReinsuranceInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]EmeaReinsuranceInspection, error) {
	const q = `SELECT inspection_no, reinsurance_ref, gross_amount, cancelled_flag, insured_name, vessel_name
		FROM qnm.emea_reinsurance_inspection WHERE inspection_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceInspection
	for rows.Next() {
		var r EmeaReinsuranceInspection
		if err := rows.Scan(&r.InspectionNo, &r.ReinsuranceRef, &r.GrossAmount, &r.CancelledFlag, &r.InsuredName, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceInspectionWithinAuthority2 validates emea reinsurance inspection when the vessel changes flag.
func IsEmeaReinsuranceInspectionWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceInspectionByTaxAmount returns every emea reinsurance inspection matching the tax amount.
func (s *Store) FindEmeaReinsuranceInspectionByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaReinsuranceInspection, error) {
	const q = `SELECT inspection_no, reinsurance_ref, gross_amount, cancelled_flag, insured_name, vessel_name
		FROM qnm.emea_reinsurance_inspection WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceInspectionByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceInspection
	for rows.Next() {
		var r EmeaReinsuranceInspection
		if err := rows.Scan(&r.InspectionNo, &r.ReinsuranceRef, &r.GrossAmount, &r.CancelledFlag, &r.InsuredName, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceInspectionWithinAuthority3 reconciles emea reinsurance inspection so finance can reconcile.
func IsEmeaReinsuranceInspectionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInspectionWithinTolerance2 allocates emea reinsurance inspection for the quarter-end accrual.
func IsEmeaReinsuranceInspectionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceInspectionWithinAuthority4 archives emea reinsurance inspection for the nightly close.
func IsEmeaReinsuranceInspectionWithinAuthority4(amount float64, ceiling float64) bool {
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

