// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac liability reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilityReconciliationByReconciliationNo returns every apac liability reconciliation matching the reconciliation no.
func (s *Store) FindApacLiabilityReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]ApacLiabilityReconciliation, error) {
	const q = `SELECT reconciliation_no, liability_ref, gross_amount, country_code, rate_pct, port_of_discharge
		FROM qnm.apac_liability_reconciliation WHERE reconciliation_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityReconciliation
	for rows.Next() {
		var r ApacLiabilityReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.LiabilityRef, &r.GrossAmount, &r.CountryCode, &r.RatePct, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityReconciliationByCountryCode returns every apac liability reconciliation matching the country code.
func (s *Store) FindApacLiabilityReconciliationByCountryCode(ctx context.Context, countryCode string) ([]ApacLiabilityReconciliation, error) {
	const q = `SELECT reconciliation_no, liability_ref, gross_amount, country_code, rate_pct, port_of_discharge
		FROM qnm.apac_liability_reconciliation WHERE country_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityReconciliationByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityReconciliation
	for rows.Next() {
		var r ApacLiabilityReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.LiabilityRef, &r.GrossAmount, &r.CountryCode, &r.RatePct, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityReconciliationByPortOfDischarge returns every apac liability reconciliation matching the port of discharge.
func (s *Store) FindApacLiabilityReconciliationByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ApacLiabilityReconciliation, error) {
	const q = `SELECT reconciliation_no, liability_ref, gross_amount, country_code, rate_pct, port_of_discharge
		FROM qnm.apac_liability_reconciliation WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityReconciliationByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityReconciliation
	for rows.Next() {
		var r ApacLiabilityReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.LiabilityRef, &r.GrossAmount, &r.CountryCode, &r.RatePct, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityReconciliationByReconciliationNo2 returns every apac liability reconciliation matching the reconciliation no.
func (s *Store) FindApacLiabilityReconciliationByReconciliationNo2(ctx context.Context, reconciliationNo string) ([]ApacLiabilityReconciliation, error) {
	const q = `SELECT reconciliation_no, liability_ref, gross_amount, country_code, rate_pct, port_of_discharge
		FROM qnm.apac_liability_reconciliation WHERE reconciliation_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityReconciliationByReconciliationNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityReconciliation
	for rows.Next() {
		var r ApacLiabilityReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.LiabilityRef, &r.GrossAmount, &r.CountryCode, &r.RatePct, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityReconciliationWithinAppetite4 approves apac liability reconciliation once the treaty year rolls over.
func IsApacLiabilityReconciliationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinAuthority3 posts apac liability reconciliation once the treaty year rolls over.
func IsApacLiabilityReconciliationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinTolerance3 validates apac liability reconciliation so finance can reconcile.
func IsApacLiabilityReconciliationWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindApacLiabilityReconciliationByPortOfDischarge2 returns every apac liability reconciliation matching the port of discharge.
func (s *Store) FindApacLiabilityReconciliationByPortOfDischarge2(ctx context.Context, portOfDischarge string) ([]ApacLiabilityReconciliation, error) {
	const q = `SELECT reconciliation_no, liability_ref, gross_amount, country_code, rate_pct, port_of_discharge
		FROM qnm.apac_liability_reconciliation WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityReconciliationByPortOfDischarge2: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityReconciliation
	for rows.Next() {
		var r ApacLiabilityReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.LiabilityRef, &r.GrossAmount, &r.CountryCode, &r.RatePct, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

