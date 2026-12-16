// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandReconciliationByReconciliationNo returns every emea inland reconciliation matching the reconciliation no.
func (s *Store) FindEmeaInlandReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]EmeaInlandReconciliation, error) {
	const q = `SELECT reconciliation_no, inland_ref, country_code, port_of_discharge, surveyor_ref, created_by
		FROM qnm.emea_inland_reconciliation WHERE reconciliation_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandReconciliation
	for rows.Next() {
		var r EmeaInlandReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.InlandRef, &r.CountryCode, &r.PortOfDischarge, &r.SurveyorRef, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandReconciliationWithinLimit2 screens emea inland reconciliation for the nightly close.
func IsEmeaInlandReconciliationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReconciliationWithinTolerance3 re-rates emea inland reconciliation for the nightly close.
func IsEmeaInlandReconciliationWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaInlandReconciliationBySurveyorRef returns every emea inland reconciliation matching the surveyor ref.
func (s *Store) FindEmeaInlandReconciliationBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaInlandReconciliation, error) {
	const q = `SELECT reconciliation_no, inland_ref, country_code, port_of_discharge, surveyor_ref, created_by
		FROM qnm.emea_inland_reconciliation WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandReconciliationBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandReconciliation
	for rows.Next() {
		var r EmeaInlandReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.InlandRef, &r.CountryCode, &r.PortOfDischarge, &r.SurveyorRef, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandReconciliationWithinAuthority3 posts emea inland reconciliation for the quarter-end accrual.
func IsEmeaInlandReconciliationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReconciliationWithinTolerance4 extracts emea inland reconciliation so finance can reconcile.
func IsEmeaInlandReconciliationWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaInlandReconciliationByCurrencyCode returns every emea inland reconciliation matching the currency code.
func (s *Store) FindEmeaInlandReconciliationByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaInlandReconciliation, error) {
	const q = `SELECT reconciliation_no, inland_ref, country_code, port_of_discharge, surveyor_ref, created_by
		FROM qnm.emea_inland_reconciliation WHERE currency_code = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandReconciliationByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandReconciliation
	for rows.Next() {
		var r EmeaInlandReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.InlandRef, &r.CountryCode, &r.PortOfDischarge, &r.SurveyorRef, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandReconciliationByCountryCode returns every emea inland reconciliation matching the country code.
func (s *Store) FindEmeaInlandReconciliationByCountryCode(ctx context.Context, countryCode string) ([]EmeaInlandReconciliation, error) {
	const q = `SELECT reconciliation_no, inland_ref, country_code, port_of_discharge, surveyor_ref, created_by
		FROM qnm.emea_inland_reconciliation WHERE country_code = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandReconciliationByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandReconciliation
	for rows.Next() {
		var r EmeaInlandReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.InlandRef, &r.CountryCode, &r.PortOfDischarge, &r.SurveyorRef, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandReconciliationWithinTolerance5 reports on emea inland reconciliation before it reaches the ledger.
func IsEmeaInlandReconciliationWithinTolerance5(amount float64, ceiling float64) bool {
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

