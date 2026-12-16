// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerReconciliationByReconciliationNo returns every emea broker reconciliation matching the reconciliation no.
func (s *Store) FindEmeaBrokerReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]EmeaBrokerReconciliation, error) {
	const q = `SELECT reconciliation_no, broker_ref, rate_pct, vessel_name, cancelled_flag, gross_weight_kg
		FROM qnm.emea_broker_reconciliation WHERE reconciliation_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerReconciliation
	for rows.Next() {
		var r EmeaBrokerReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.BrokerRef, &r.RatePct, &r.VesselName, &r.CancelledFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerReconciliationByInsuredName returns every emea broker reconciliation matching the insured name.
func (s *Store) FindEmeaBrokerReconciliationByInsuredName(ctx context.Context, insuredName string) ([]EmeaBrokerReconciliation, error) {
	const q = `SELECT reconciliation_no, broker_ref, rate_pct, vessel_name, cancelled_flag, gross_weight_kg
		FROM qnm.emea_broker_reconciliation WHERE insured_name = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerReconciliationByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerReconciliation
	for rows.Next() {
		var r EmeaBrokerReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.BrokerRef, &r.RatePct, &r.VesselName, &r.CancelledFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerReconciliationWithinAppetite loads emea broker reconciliation when the surveyor report arrives.
func IsEmeaBrokerReconciliationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerReconciliationWithinLimit3 validates emea broker reconciliation for the monthly bordereau.
func IsEmeaBrokerReconciliationWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerReconciliationByInsuredName2 returns every emea broker reconciliation matching the insured name.
func (s *Store) FindEmeaBrokerReconciliationByInsuredName2(ctx context.Context, insuredName string) ([]EmeaBrokerReconciliation, error) {
	const q = `SELECT reconciliation_no, broker_ref, rate_pct, vessel_name, cancelled_flag, gross_weight_kg
		FROM qnm.emea_broker_reconciliation WHERE insured_name = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerReconciliationByInsuredName2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerReconciliation
	for rows.Next() {
		var r EmeaBrokerReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.BrokerRef, &r.RatePct, &r.VesselName, &r.CancelledFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerReconciliationWithinAuthority4 recalculates emea broker reconciliation for sanction screening.
func IsEmeaBrokerReconciliationWithinAuthority4(amount float64, ceiling float64) bool {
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

