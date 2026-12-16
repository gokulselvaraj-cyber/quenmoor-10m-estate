// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea cargo reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoReconciliationByReconciliationNo returns every emea cargo reconciliation matching the reconciliation no.
func (s *Store) FindEmeaCargoReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]EmeaCargoReconciliation, error) {
	const q = `SELECT reconciliation_no, cargo_ref, rate_pct, expiry_date, lien_flag, priority
		FROM qnm.emea_cargo_reconciliation WHERE reconciliation_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReconciliation
	for rows.Next() {
		var r EmeaCargoReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.CargoRef, &r.RatePct, &r.ExpiryDate, &r.LienFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoReconciliationByReconciliationNo2 returns every emea cargo reconciliation matching the reconciliation no.
func (s *Store) FindEmeaCargoReconciliationByReconciliationNo2(ctx context.Context, reconciliationNo string) ([]EmeaCargoReconciliation, error) {
	const q = `SELECT reconciliation_no, cargo_ref, rate_pct, expiry_date, lien_flag, priority
		FROM qnm.emea_cargo_reconciliation WHERE reconciliation_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReconciliationByReconciliationNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReconciliation
	for rows.Next() {
		var r EmeaCargoReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.CargoRef, &r.RatePct, &r.ExpiryDate, &r.LienFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoReconciliationWithinTolerance screens emea cargo reconciliation for the claims handler queue.
func IsEmeaCargoReconciliationWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaCargoReconciliationByPriority returns every emea cargo reconciliation matching the priority.
func (s *Store) FindEmeaCargoReconciliationByPriority(ctx context.Context, priority int) ([]EmeaCargoReconciliation, error) {
	const q = `SELECT reconciliation_no, cargo_ref, rate_pct, expiry_date, lien_flag, priority
		FROM qnm.emea_cargo_reconciliation WHERE priority = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReconciliationByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReconciliation
	for rows.Next() {
		var r EmeaCargoReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.CargoRef, &r.RatePct, &r.ExpiryDate, &r.LienFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoReconciliationByReserveAmount returns every emea cargo reconciliation matching the reserve amount.
func (s *Store) FindEmeaCargoReconciliationByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaCargoReconciliation, error) {
	const q = `SELECT reconciliation_no, cargo_ref, rate_pct, expiry_date, lien_flag, priority
		FROM qnm.emea_cargo_reconciliation WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReconciliationByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReconciliation
	for rows.Next() {
		var r EmeaCargoReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.CargoRef, &r.RatePct, &r.ExpiryDate, &r.LienFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoReconciliationByCancelledFlag returns every emea cargo reconciliation matching the cancelled flag.
func (s *Store) FindEmeaCargoReconciliationByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaCargoReconciliation, error) {
	const q = `SELECT reconciliation_no, cargo_ref, rate_pct, expiry_date, lien_flag, priority
		FROM qnm.emea_cargo_reconciliation WHERE cancelled_flag = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReconciliationByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReconciliation
	for rows.Next() {
		var r EmeaCargoReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.CargoRef, &r.RatePct, &r.ExpiryDate, &r.LienFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoReconciliationWithinTolerance2 reverses emea cargo reconciliation for the monthly bordereau.
func IsEmeaCargoReconciliationWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoReconciliationByExpiryDate returns every emea cargo reconciliation matching the expiry date.
func (s *Store) FindEmeaCargoReconciliationByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaCargoReconciliation, error) {
	const q = `SELECT reconciliation_no, cargo_ref, rate_pct, expiry_date, lien_flag, priority
		FROM qnm.emea_cargo_reconciliation WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReconciliationByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReconciliation
	for rows.Next() {
		var r EmeaCargoReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.CargoRef, &r.RatePct, &r.ExpiryDate, &r.LienFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoReconciliationByPortOfLoading returns every emea cargo reconciliation matching the port of loading.
func (s *Store) FindEmeaCargoReconciliationByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaCargoReconciliation, error) {
	const q = `SELECT reconciliation_no, cargo_ref, rate_pct, expiry_date, lien_flag, priority
		FROM qnm.emea_cargo_reconciliation WHERE port_of_loading = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReconciliationByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReconciliation
	for rows.Next() {
		var r EmeaCargoReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.CargoRef, &r.RatePct, &r.ExpiryDate, &r.LienFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

