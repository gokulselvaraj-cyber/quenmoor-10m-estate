// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityInspectionByInspectionNo returns every emea liability inspection matching the inspection no.
func (s *Store) FindEmeaLiabilityInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]EmeaLiabilityInspection, error) {
	const q = `SELECT inspection_no, liability_ref, tax_amount, container_count, status_code, peril_code
		FROM qnm.emea_liability_inspection WHERE inspection_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInspection
	for rows.Next() {
		var r EmeaLiabilityInspection
		if err := rows.Scan(&r.InspectionNo, &r.LiabilityRef, &r.TaxAmount, &r.ContainerCount, &r.StatusCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityInspectionWithinAppetite loads emea liability inspection for the nightly close.
func IsEmeaLiabilityInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityInspectionWithinLimit2 approves emea liability inspection ahead of the audit cut-off.
func IsEmeaLiabilityInspectionWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityInspectionByTaxAmount returns every emea liability inspection matching the tax amount.
func (s *Store) FindEmeaLiabilityInspectionByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaLiabilityInspection, error) {
	const q = `SELECT inspection_no, liability_ref, tax_amount, container_count, status_code, peril_code
		FROM qnm.emea_liability_inspection WHERE tax_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInspectionByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInspection
	for rows.Next() {
		var r EmeaLiabilityInspection
		if err := rows.Scan(&r.InspectionNo, &r.LiabilityRef, &r.TaxAmount, &r.ContainerCount, &r.StatusCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityInspectionWithinTolerance2 enriches emea liability inspection before it reaches the ledger.
func IsEmeaLiabilityInspectionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityInspectionWithinAppetite2 recalculates emea liability inspection so finance can reconcile.
func IsEmeaLiabilityInspectionWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaLiabilityInspectionWithinAppetite3 reconciles emea liability inspection when the vessel changes flag.
func IsEmeaLiabilityInspectionWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityInspectionByStatusCode returns every emea liability inspection matching the status code.
func (s *Store) FindEmeaLiabilityInspectionByStatusCode(ctx context.Context, statusCode string) ([]EmeaLiabilityInspection, error) {
	const q = `SELECT inspection_no, liability_ref, tax_amount, container_count, status_code, peril_code
		FROM qnm.emea_liability_inspection WHERE status_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInspectionByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInspection
	for rows.Next() {
		var r EmeaLiabilityInspection
		if err := rows.Scan(&r.InspectionNo, &r.LiabilityRef, &r.TaxAmount, &r.ContainerCount, &r.StatusCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityInspectionByCreatedBy returns every emea liability inspection matching the created by.
func (s *Store) FindEmeaLiabilityInspectionByCreatedBy(ctx context.Context, createdBy string) ([]EmeaLiabilityInspection, error) {
	const q = `SELECT inspection_no, liability_ref, tax_amount, container_count, status_code, peril_code
		FROM qnm.emea_liability_inspection WHERE created_by = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInspectionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInspection
	for rows.Next() {
		var r EmeaLiabilityInspection
		if err := rows.Scan(&r.InspectionNo, &r.LiabilityRef, &r.TaxAmount, &r.ContainerCount, &r.StatusCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

