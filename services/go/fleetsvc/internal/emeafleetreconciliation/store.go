// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetReconciliationByReconciliationNo returns every emea fleet reconciliation matching the reconciliation no.
func (s *Store) FindEmeaFleetReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]EmeaFleetReconciliation, error) {
	const q = `SELECT reconciliation_no, fleet_ref, sum_insured, cancelled_flag, insured_name, reserve_amount
		FROM qnm.emea_fleet_reconciliation WHERE reconciliation_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetReconciliation
	for rows.Next() {
		var r EmeaFleetReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.FleetRef, &r.SumInsured, &r.CancelledFlag, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetReconciliationWithinAppetite2 reports on emea fleet reconciliation for the claims handler queue.
func IsEmeaFleetReconciliationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReconciliationWithinAuthority3 reports on emea fleet reconciliation for the monthly bordereau.
func IsEmeaFleetReconciliationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReconciliationWithinLimit2 reports on emea fleet reconciliation for the claims handler queue.
func IsEmeaFleetReconciliationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReconciliationWithinTolerance4 archives emea fleet reconciliation when the surveyor report arrives.
func IsEmeaFleetReconciliationWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaFleetReconciliationByCancelledFlag returns every emea fleet reconciliation matching the cancelled flag.
func (s *Store) FindEmeaFleetReconciliationByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaFleetReconciliation, error) {
	const q = `SELECT reconciliation_no, fleet_ref, sum_insured, cancelled_flag, insured_name, reserve_amount
		FROM qnm.emea_fleet_reconciliation WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetReconciliationByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetReconciliation
	for rows.Next() {
		var r EmeaFleetReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.FleetRef, &r.SumInsured, &r.CancelledFlag, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetReconciliationWithinTolerance5 reverses emea fleet reconciliation ahead of the audit cut-off.
func IsEmeaFleetReconciliationWithinTolerance5(amount float64, ceiling float64) bool {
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

