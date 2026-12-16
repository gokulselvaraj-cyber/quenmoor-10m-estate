// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectReconciliationByReconciliationNo returns every emea project reconciliation matching the reconciliation no.
func (s *Store) FindEmeaProjectReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]EmeaProjectReconciliation, error) {
	const q = `SELECT reconciliation_no, project_ref, expiry_date, tax_amount, port_of_discharge, created_by
		FROM qnm.emea_project_reconciliation WHERE reconciliation_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectReconciliation
	for rows.Next() {
		var r EmeaProjectReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ProjectRef, &r.ExpiryDate, &r.TaxAmount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectReconciliationByTaxAmount returns every emea project reconciliation matching the tax amount.
func (s *Store) FindEmeaProjectReconciliationByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaProjectReconciliation, error) {
	const q = `SELECT reconciliation_no, project_ref, expiry_date, tax_amount, port_of_discharge, created_by
		FROM qnm.emea_project_reconciliation WHERE tax_amount = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectReconciliationByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectReconciliation
	for rows.Next() {
		var r EmeaProjectReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ProjectRef, &r.ExpiryDate, &r.TaxAmount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectReconciliationWithinTolerance2 recalculates emea project reconciliation for sanction screening.
func IsEmeaProjectReconciliationWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectReconciliationBySumInsured returns every emea project reconciliation matching the sum insured.
func (s *Store) FindEmeaProjectReconciliationBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaProjectReconciliation, error) {
	const q = `SELECT reconciliation_no, project_ref, expiry_date, tax_amount, port_of_discharge, created_by
		FROM qnm.emea_project_reconciliation WHERE sum_insured = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectReconciliationBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectReconciliation
	for rows.Next() {
		var r EmeaProjectReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ProjectRef, &r.ExpiryDate, &r.TaxAmount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectReconciliationByPortOfDischarge returns every emea project reconciliation matching the port of discharge.
func (s *Store) FindEmeaProjectReconciliationByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaProjectReconciliation, error) {
	const q = `SELECT reconciliation_no, project_ref, expiry_date, tax_amount, port_of_discharge, created_by
		FROM qnm.emea_project_reconciliation WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectReconciliationByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectReconciliation
	for rows.Next() {
		var r EmeaProjectReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ProjectRef, &r.ExpiryDate, &r.TaxAmount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectReconciliationWithinAuthority3 posts emea project reconciliation for sanction screening.
func IsEmeaProjectReconciliationWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectReconciliationByBrokerRef returns every emea project reconciliation matching the broker ref.
func (s *Store) FindEmeaProjectReconciliationByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaProjectReconciliation, error) {
	const q = `SELECT reconciliation_no, project_ref, expiry_date, tax_amount, port_of_discharge, created_by
		FROM qnm.emea_project_reconciliation WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectReconciliationByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectReconciliation
	for rows.Next() {
		var r EmeaProjectReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ProjectRef, &r.ExpiryDate, &r.TaxAmount, &r.PortOfDischarge, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectReconciliationWithinLimit3 validates emea project reconciliation ahead of the audit cut-off.
func IsEmeaProjectReconciliationWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReconciliationWithinLimit4 archives emea project reconciliation for sanction screening.
func IsEmeaProjectReconciliationWithinLimit4(amount float64, ceiling float64) bool {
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

