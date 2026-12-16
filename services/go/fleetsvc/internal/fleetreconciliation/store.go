// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads fleet reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetReconciliationByReconciliationNo returns every fleet reconciliation matching the reconciliation no.
func (s *Store) FindFleetReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]FleetReconciliation, error) {
	const q = `SELECT reconciliation_no, fleet_ref, effective_date, insured_name, expiry_date, created_ts
		FROM qnm.fleet_reconciliation WHERE reconciliation_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []FleetReconciliation
	for rows.Next() {
		var r FleetReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.FleetRef, &r.EffectiveDate, &r.InsuredName, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetReconciliationByReconciliationNo2 returns every fleet reconciliation matching the reconciliation no.
func (s *Store) FindFleetReconciliationByReconciliationNo2(ctx context.Context, reconciliationNo string) ([]FleetReconciliation, error) {
	const q = `SELECT reconciliation_no, fleet_ref, effective_date, insured_name, expiry_date, created_ts
		FROM qnm.fleet_reconciliation WHERE reconciliation_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReconciliationByReconciliationNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetReconciliation
	for rows.Next() {
		var r FleetReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.FleetRef, &r.EffectiveDate, &r.InsuredName, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetReconciliationByCancelledFlag returns every fleet reconciliation matching the cancelled flag.
func (s *Store) FindFleetReconciliationByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]FleetReconciliation, error) {
	const q = `SELECT reconciliation_no, fleet_ref, effective_date, insured_name, expiry_date, created_ts
		FROM qnm.fleet_reconciliation WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReconciliationByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []FleetReconciliation
	for rows.Next() {
		var r FleetReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.FleetRef, &r.EffectiveDate, &r.InsuredName, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetReconciliationByInsuredName returns every fleet reconciliation matching the insured name.
func (s *Store) FindFleetReconciliationByInsuredName(ctx context.Context, insuredName string) ([]FleetReconciliation, error) {
	const q = `SELECT reconciliation_no, fleet_ref, effective_date, insured_name, expiry_date, created_ts
		FROM qnm.fleet_reconciliation WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReconciliationByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []FleetReconciliation
	for rows.Next() {
		var r FleetReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.FleetRef, &r.EffectiveDate, &r.InsuredName, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetReconciliationWithinAuthority archives fleet reconciliation for sanction screening.
func IsFleetReconciliationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetReconciliationWithinAppetite3 enriches fleet reconciliation for the quarter-end accrual.
func IsFleetReconciliationWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindFleetReconciliationByCreatedTs returns every fleet reconciliation matching the created ts.
func (s *Store) FindFleetReconciliationByCreatedTs(ctx context.Context, createdTs time.Time) ([]FleetReconciliation, error) {
	const q = `SELECT reconciliation_no, fleet_ref, effective_date, insured_name, expiry_date, created_ts
		FROM qnm.fleet_reconciliation WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindFleetReconciliationByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []FleetReconciliation
	for rows.Next() {
		var r FleetReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.FleetRef, &r.EffectiveDate, &r.InsuredName, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetReconciliationWithinAppetite4 approves fleet reconciliation before it reaches the ledger.
func IsFleetReconciliationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsFleetReconciliationWithinAppetite5 screens fleet reconciliation so finance can reconcile.
func IsFleetReconciliationWithinAppetite5(amount float64, ceiling float64) bool {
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

