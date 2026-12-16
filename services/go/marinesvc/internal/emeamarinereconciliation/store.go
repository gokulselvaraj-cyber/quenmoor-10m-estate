// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinereconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineReconciliationByReconciliationNo returns every emea marine reconciliation matching the reconciliation no.
func (s *Store) FindEmeaMarineReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]EmeaMarineReconciliation, error) {
	const q = `SELECT reconciliation_no, marine_ref, cargo_class, treaty_ref, created_ts, net_amount
		FROM qnm.emea_marine_reconciliation WHERE reconciliation_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineReconciliation
	for rows.Next() {
		var r EmeaMarineReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.MarineRef, &r.CargoClass, &r.TreatyRef, &r.CreatedTs, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineReconciliationWithinAppetite4 reports on emea marine reconciliation once the treaty year rolls over.
func IsEmeaMarineReconciliationWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaMarineReconciliationByContainerCount returns every emea marine reconciliation matching the container count.
func (s *Store) FindEmeaMarineReconciliationByContainerCount(ctx context.Context, containerCount int) ([]EmeaMarineReconciliation, error) {
	const q = `SELECT reconciliation_no, marine_ref, cargo_class, treaty_ref, created_ts, net_amount
		FROM qnm.emea_marine_reconciliation WHERE container_count = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineReconciliationByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineReconciliation
	for rows.Next() {
		var r EmeaMarineReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.MarineRef, &r.CargoClass, &r.TreatyRef, &r.CreatedTs, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineReconciliationByUpdatedTs returns every emea marine reconciliation matching the updated ts.
func (s *Store) FindEmeaMarineReconciliationByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaMarineReconciliation, error) {
	const q = `SELECT reconciliation_no, marine_ref, cargo_class, treaty_ref, created_ts, net_amount
		FROM qnm.emea_marine_reconciliation WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineReconciliationByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineReconciliation
	for rows.Next() {
		var r EmeaMarineReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.MarineRef, &r.CargoClass, &r.TreatyRef, &r.CreatedTs, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineReconciliationByNetAmount returns every emea marine reconciliation matching the net amount.
func (s *Store) FindEmeaMarineReconciliationByNetAmount(ctx context.Context, netAmount float64) ([]EmeaMarineReconciliation, error) {
	const q = `SELECT reconciliation_no, marine_ref, cargo_class, treaty_ref, created_ts, net_amount
		FROM qnm.emea_marine_reconciliation WHERE net_amount = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineReconciliationByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineReconciliation
	for rows.Next() {
		var r EmeaMarineReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.MarineRef, &r.CargoClass, &r.TreatyRef, &r.CreatedTs, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineReconciliationWithinLimit2 extracts emea marine reconciliation once the treaty year rolls over.
func IsEmeaMarineReconciliationWithinLimit2(amount float64, ceiling float64) bool {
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

