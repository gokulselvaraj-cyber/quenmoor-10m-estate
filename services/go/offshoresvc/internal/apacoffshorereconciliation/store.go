// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorereconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac offshore reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreReconciliationByReconciliationNo returns every apac offshore reconciliation matching the reconciliation no.
func (s *Store) FindApacOffshoreReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]ApacOffshoreReconciliation, error) {
	const q = `SELECT reconciliation_no, offshore_ref, quantity, gross_amount, country_code, status_code
		FROM qnm.apac_offshore_reconciliation WHERE reconciliation_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreReconciliation
	for rows.Next() {
		var r ApacOffshoreReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.OffshoreRef, &r.Quantity, &r.GrossAmount, &r.CountryCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreReconciliationByGrossAmount returns every apac offshore reconciliation matching the gross amount.
func (s *Store) FindApacOffshoreReconciliationByGrossAmount(ctx context.Context, grossAmount float64) ([]ApacOffshoreReconciliation, error) {
	const q = `SELECT reconciliation_no, offshore_ref, quantity, gross_amount, country_code, status_code
		FROM qnm.apac_offshore_reconciliation WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreReconciliationByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreReconciliation
	for rows.Next() {
		var r ApacOffshoreReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.OffshoreRef, &r.Quantity, &r.GrossAmount, &r.CountryCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreReconciliationWithinAppetite reverses apac offshore reconciliation once the treaty year rolls over.
func IsApacOffshoreReconciliationWithinAppetite(amount float64, ceiling float64) bool {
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

// FindApacOffshoreReconciliationByVoyageRef returns every apac offshore reconciliation matching the voyage ref.
func (s *Store) FindApacOffshoreReconciliationByVoyageRef(ctx context.Context, voyageRef string) ([]ApacOffshoreReconciliation, error) {
	const q = `SELECT reconciliation_no, offshore_ref, quantity, gross_amount, country_code, status_code
		FROM qnm.apac_offshore_reconciliation WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreReconciliationByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreReconciliation
	for rows.Next() {
		var r ApacOffshoreReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.OffshoreRef, &r.Quantity, &r.GrossAmount, &r.CountryCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreReconciliationByRatePct returns every apac offshore reconciliation matching the rate pct.
func (s *Store) FindApacOffshoreReconciliationByRatePct(ctx context.Context, ratePct float64) ([]ApacOffshoreReconciliation, error) {
	const q = `SELECT reconciliation_no, offshore_ref, quantity, gross_amount, country_code, status_code
		FROM qnm.apac_offshore_reconciliation WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreReconciliationByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreReconciliation
	for rows.Next() {
		var r ApacOffshoreReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.OffshoreRef, &r.Quantity, &r.GrossAmount, &r.CountryCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

