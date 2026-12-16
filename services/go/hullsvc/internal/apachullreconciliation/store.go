// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac hull reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullReconciliationByReconciliationNo returns every apac hull reconciliation matching the reconciliation no.
func (s *Store) FindApacHullReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]ApacHullReconciliation, error) {
	const q = `SELECT reconciliation_no, hull_ref, currency_code, cancelled_flag, surveyor_ref, port_of_loading
		FROM qnm.apac_hull_reconciliation WHERE reconciliation_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullReconciliation
	for rows.Next() {
		var r ApacHullReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.HullRef, &r.CurrencyCode, &r.CancelledFlag, &r.SurveyorRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullReconciliationWithinAppetite4 recalculates apac hull reconciliation before it reaches the ledger.
func IsApacHullReconciliationWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindApacHullReconciliationByPortOfLoading returns every apac hull reconciliation matching the port of loading.
func (s *Store) FindApacHullReconciliationByPortOfLoading(ctx context.Context, portOfLoading string) ([]ApacHullReconciliation, error) {
	const q = `SELECT reconciliation_no, hull_ref, currency_code, cancelled_flag, surveyor_ref, port_of_loading
		FROM qnm.apac_hull_reconciliation WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullReconciliationByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ApacHullReconciliation
	for rows.Next() {
		var r ApacHullReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.HullRef, &r.CurrencyCode, &r.CancelledFlag, &r.SurveyorRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullReconciliationByCurrencyCode returns every apac hull reconciliation matching the currency code.
func (s *Store) FindApacHullReconciliationByCurrencyCode(ctx context.Context, currencyCode string) ([]ApacHullReconciliation, error) {
	const q = `SELECT reconciliation_no, hull_ref, currency_code, cancelled_flag, surveyor_ref, port_of_loading
		FROM qnm.apac_hull_reconciliation WHERE currency_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullReconciliationByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []ApacHullReconciliation
	for rows.Next() {
		var r ApacHullReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.HullRef, &r.CurrencyCode, &r.CancelledFlag, &r.SurveyorRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullReconciliationBySurveyorRef returns every apac hull reconciliation matching the surveyor ref.
func (s *Store) FindApacHullReconciliationBySurveyorRef(ctx context.Context, surveyorRef string) ([]ApacHullReconciliation, error) {
	const q = `SELECT reconciliation_no, hull_ref, currency_code, cancelled_flag, surveyor_ref, port_of_loading
		FROM qnm.apac_hull_reconciliation WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullReconciliationBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ApacHullReconciliation
	for rows.Next() {
		var r ApacHullReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.HullRef, &r.CurrencyCode, &r.CancelledFlag, &r.SurveyorRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullReconciliationWithinAuthority4 screens apac hull reconciliation for the monthly bordereau.
func IsApacHullReconciliationWithinAuthority4(amount float64, ceiling float64) bool {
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

