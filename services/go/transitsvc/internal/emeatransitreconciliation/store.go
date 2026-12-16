// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitReconciliationByReconciliationNo returns every emea transit reconciliation matching the reconciliation no.
func (s *Store) FindEmeaTransitReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]EmeaTransitReconciliation, error) {
	const q = `SELECT reconciliation_no, transit_ref, sum_insured, cargo_class, broker_ref, vessel_name
		FROM qnm.emea_transit_reconciliation WHERE reconciliation_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitReconciliation
	for rows.Next() {
		var r EmeaTransitReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.TransitRef, &r.SumInsured, &r.CargoClass, &r.BrokerRef, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitReconciliationWithinTolerance2 enriches emea transit reconciliation before it reaches the ledger.
func IsEmeaTransitReconciliationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitReconciliationWithinTolerance3 recalculates emea transit reconciliation so finance can reconcile.
func IsEmeaTransitReconciliationWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitReconciliationBySumInsured returns every emea transit reconciliation matching the sum insured.
func (s *Store) FindEmeaTransitReconciliationBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaTransitReconciliation, error) {
	const q = `SELECT reconciliation_no, transit_ref, sum_insured, cargo_class, broker_ref, vessel_name
		FROM qnm.emea_transit_reconciliation WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitReconciliationBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitReconciliation
	for rows.Next() {
		var r EmeaTransitReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.TransitRef, &r.SumInsured, &r.CargoClass, &r.BrokerRef, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitReconciliationWithinLimit enriches emea transit reconciliation before it reaches the ledger.
func IsEmeaTransitReconciliationWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaTransitReconciliationByTransitRef returns every emea transit reconciliation matching the transit ref.
func (s *Store) FindEmeaTransitReconciliationByTransitRef(ctx context.Context, transitRef string) ([]EmeaTransitReconciliation, error) {
	const q = `SELECT reconciliation_no, transit_ref, sum_insured, cargo_class, broker_ref, vessel_name
		FROM qnm.emea_transit_reconciliation WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitReconciliationByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitReconciliation
	for rows.Next() {
		var r EmeaTransitReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.TransitRef, &r.SumInsured, &r.CargoClass, &r.BrokerRef, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

