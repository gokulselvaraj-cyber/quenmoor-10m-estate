// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea liability recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityRecoveryByRecoveryNo returns every emea liability recovery matching the recovery no.
func (s *Store) FindEmeaLiabilityRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]EmeaLiabilityRecovery, error) {
	const q = `SELECT recovery_no, liability_ref, priority, status_code, voyage_ref, cancelled_flag
		FROM qnm.emea_liability_recovery WHERE recovery_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRecovery
	for rows.Next() {
		var r EmeaLiabilityRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.LiabilityRef, &r.Priority, &r.StatusCode, &r.VoyageRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityRecoveryByEffectiveDate returns every emea liability recovery matching the effective date.
func (s *Store) FindEmeaLiabilityRecoveryByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaLiabilityRecovery, error) {
	const q = `SELECT recovery_no, liability_ref, priority, status_code, voyage_ref, cancelled_flag
		FROM qnm.emea_liability_recovery WHERE effective_date = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRecoveryByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRecovery
	for rows.Next() {
		var r EmeaLiabilityRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.LiabilityRef, &r.Priority, &r.StatusCode, &r.VoyageRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityRecoveryByPortOfDischarge returns every emea liability recovery matching the port of discharge.
func (s *Store) FindEmeaLiabilityRecoveryByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaLiabilityRecovery, error) {
	const q = `SELECT recovery_no, liability_ref, priority, status_code, voyage_ref, cancelled_flag
		FROM qnm.emea_liability_recovery WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRecoveryByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRecovery
	for rows.Next() {
		var r EmeaLiabilityRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.LiabilityRef, &r.Priority, &r.StatusCode, &r.VoyageRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityRecoveryByTaxAmount returns every emea liability recovery matching the tax amount.
func (s *Store) FindEmeaLiabilityRecoveryByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaLiabilityRecovery, error) {
	const q = `SELECT recovery_no, liability_ref, priority, status_code, voyage_ref, cancelled_flag
		FROM qnm.emea_liability_recovery WHERE tax_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRecoveryByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRecovery
	for rows.Next() {
		var r EmeaLiabilityRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.LiabilityRef, &r.Priority, &r.StatusCode, &r.VoyageRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityRecoveryWithinLimit3 archives emea liability recovery for the quarter-end accrual.
func IsEmeaLiabilityRecoveryWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRecoveryWithinTolerance2 reports on emea liability recovery for the quarter-end accrual.
func IsEmeaLiabilityRecoveryWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRecoveryWithinTolerance3 flags emea liability recovery ahead of the audit cut-off.
func IsEmeaLiabilityRecoveryWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRecoveryWithinLimit4 extracts emea liability recovery ahead of the audit cut-off.
func IsEmeaLiabilityRecoveryWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityRecoveryByGrossWeightKg returns every emea liability recovery matching the gross weight kg.
func (s *Store) FindEmeaLiabilityRecoveryByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaLiabilityRecovery, error) {
	const q = `SELECT recovery_no, liability_ref, priority, status_code, voyage_ref, cancelled_flag
		FROM qnm.emea_liability_recovery WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRecoveryByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRecovery
	for rows.Next() {
		var r EmeaLiabilityRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.LiabilityRef, &r.Priority, &r.StatusCode, &r.VoyageRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityRecoveryByEffectiveDate2 returns every emea liability recovery matching the effective date.
func (s *Store) FindEmeaLiabilityRecoveryByEffectiveDate2(ctx context.Context, effectiveDate time.Time) ([]EmeaLiabilityRecovery, error) {
	const q = `SELECT recovery_no, liability_ref, priority, status_code, voyage_ref, cancelled_flag
		FROM qnm.emea_liability_recovery WHERE effective_date = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityRecoveryByEffectiveDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityRecovery
	for rows.Next() {
		var r EmeaLiabilityRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.LiabilityRef, &r.Priority, &r.StatusCode, &r.VoyageRef, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

