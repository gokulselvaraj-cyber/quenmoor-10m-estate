// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancereconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceReconciliationByReconciliationNo returns every emea reinsurance reconciliation matching the reconciliation no.
func (s *Store) FindEmeaReinsuranceReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]EmeaReinsuranceReconciliation, error) {
	const q = `SELECT reconciliation_no, reinsurance_ref, effective_date, country_code, net_amount, peril_code
		FROM qnm.emea_reinsurance_reconciliation WHERE reconciliation_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReconciliation
	for rows.Next() {
		var r EmeaReinsuranceReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.CountryCode, &r.NetAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceReconciliationByCountryCode returns every emea reinsurance reconciliation matching the country code.
func (s *Store) FindEmeaReinsuranceReconciliationByCountryCode(ctx context.Context, countryCode string) ([]EmeaReinsuranceReconciliation, error) {
	const q = `SELECT reconciliation_no, reinsurance_ref, effective_date, country_code, net_amount, peril_code
		FROM qnm.emea_reinsurance_reconciliation WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReconciliationByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReconciliation
	for rows.Next() {
		var r EmeaReinsuranceReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.CountryCode, &r.NetAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceReconciliationWithinAppetite5 recalculates emea reinsurance reconciliation when the vessel changes flag.
func IsEmeaReinsuranceReconciliationWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaReinsuranceReconciliationBySurveyorRef returns every emea reinsurance reconciliation matching the surveyor ref.
func (s *Store) FindEmeaReinsuranceReconciliationBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaReinsuranceReconciliation, error) {
	const q = `SELECT reconciliation_no, reinsurance_ref, effective_date, country_code, net_amount, peril_code
		FROM qnm.emea_reinsurance_reconciliation WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReconciliationBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReconciliation
	for rows.Next() {
		var r EmeaReinsuranceReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.CountryCode, &r.NetAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceReconciliationByNetAmount returns every emea reinsurance reconciliation matching the net amount.
func (s *Store) FindEmeaReinsuranceReconciliationByNetAmount(ctx context.Context, netAmount float64) ([]EmeaReinsuranceReconciliation, error) {
	const q = `SELECT reconciliation_no, reinsurance_ref, effective_date, country_code, net_amount, peril_code
		FROM qnm.emea_reinsurance_reconciliation WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReconciliationByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReconciliation
	for rows.Next() {
		var r EmeaReinsuranceReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.CountryCode, &r.NetAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

