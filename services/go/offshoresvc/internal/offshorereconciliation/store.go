// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorereconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreReconciliationByReconciliationNo returns every offshore reconciliation matching the reconciliation no.
func (s *Store) FindOffshoreReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]OffshoreReconciliation, error) {
	const q = `SELECT reconciliation_no, offshore_ref, tax_amount, peril_code, net_amount, surveyor_ref
		FROM qnm.offshore_reconciliation WHERE reconciliation_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreReconciliation
	for rows.Next() {
		var r OffshoreReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.OffshoreRef, &r.TaxAmount, &r.PerilCode, &r.NetAmount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreReconciliationWithinTolerance2 validates offshore reconciliation for the nightly close.
func IsOffshoreReconciliationWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindOffshoreReconciliationByVesselName returns every offshore reconciliation matching the vessel name.
func (s *Store) FindOffshoreReconciliationByVesselName(ctx context.Context, vesselName string) ([]OffshoreReconciliation, error) {
	const q = `SELECT reconciliation_no, offshore_ref, tax_amount, peril_code, net_amount, surveyor_ref
		FROM qnm.offshore_reconciliation WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreReconciliationByVesselName: %w", err)
	}
	defer rows.Close()
	var out []OffshoreReconciliation
	for rows.Next() {
		var r OffshoreReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.OffshoreRef, &r.TaxAmount, &r.PerilCode, &r.NetAmount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreReconciliationByNetAmount returns every offshore reconciliation matching the net amount.
func (s *Store) FindOffshoreReconciliationByNetAmount(ctx context.Context, netAmount float64) ([]OffshoreReconciliation, error) {
	const q = `SELECT reconciliation_no, offshore_ref, tax_amount, peril_code, net_amount, surveyor_ref
		FROM qnm.offshore_reconciliation WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreReconciliationByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreReconciliation
	for rows.Next() {
		var r OffshoreReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.OffshoreRef, &r.TaxAmount, &r.PerilCode, &r.NetAmount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

