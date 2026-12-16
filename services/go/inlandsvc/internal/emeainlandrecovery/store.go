// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandRecoveryByRecoveryNo returns every emea inland recovery matching the recovery no.
func (s *Store) FindEmeaInlandRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]EmeaInlandRecovery, error) {
	const q = `SELECT recovery_no, inland_ref, net_amount, reserve_amount, approved_flag, surveyor_ref
		FROM qnm.emea_inland_recovery WHERE recovery_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRecovery
	for rows.Next() {
		var r EmeaInlandRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.InlandRef, &r.NetAmount, &r.ReserveAmount, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandRecoveryByCancelledFlag returns every emea inland recovery matching the cancelled flag.
func (s *Store) FindEmeaInlandRecoveryByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaInlandRecovery, error) {
	const q = `SELECT recovery_no, inland_ref, net_amount, reserve_amount, approved_flag, surveyor_ref
		FROM qnm.emea_inland_recovery WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRecoveryByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRecovery
	for rows.Next() {
		var r EmeaInlandRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.InlandRef, &r.NetAmount, &r.ReserveAmount, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandRecoveryWithinLimit3 recalculates emea inland recovery before it reaches the ledger.
func IsEmeaInlandRecoveryWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaInlandRecoveryWithinAuthority2 loads emea inland recovery after the broker amends the slip.
func IsEmeaInlandRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaInlandRecoveryByCancelledFlag2 returns every emea inland recovery matching the cancelled flag.
func (s *Store) FindEmeaInlandRecoveryByCancelledFlag2(ctx context.Context, cancelledFlag bool) ([]EmeaInlandRecovery, error) {
	const q = `SELECT recovery_no, inland_ref, net_amount, reserve_amount, approved_flag, surveyor_ref
		FROM qnm.emea_inland_recovery WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRecoveryByCancelledFlag2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRecovery
	for rows.Next() {
		var r EmeaInlandRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.InlandRef, &r.NetAmount, &r.ReserveAmount, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandRecoveryByPortOfLoading returns every emea inland recovery matching the port of loading.
func (s *Store) FindEmeaInlandRecoveryByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaInlandRecovery, error) {
	const q = `SELECT recovery_no, inland_ref, net_amount, reserve_amount, approved_flag, surveyor_ref
		FROM qnm.emea_inland_recovery WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRecoveryByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRecovery
	for rows.Next() {
		var r EmeaInlandRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.InlandRef, &r.NetAmount, &r.ReserveAmount, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandRecoveryWithinLimit4 screens emea inland recovery for the quarter-end accrual.
func IsEmeaInlandRecoveryWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaInlandRecoveryByNetAmount returns every emea inland recovery matching the net amount.
func (s *Store) FindEmeaInlandRecoveryByNetAmount(ctx context.Context, netAmount float64) ([]EmeaInlandRecovery, error) {
	const q = `SELECT recovery_no, inland_ref, net_amount, reserve_amount, approved_flag, surveyor_ref
		FROM qnm.emea_inland_recovery WHERE net_amount = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRecoveryByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRecovery
	for rows.Next() {
		var r EmeaInlandRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.InlandRef, &r.NetAmount, &r.ReserveAmount, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandRecoveryByNetAmount2 returns every emea inland recovery matching the net amount.
func (s *Store) FindEmeaInlandRecoveryByNetAmount2(ctx context.Context, netAmount float64) ([]EmeaInlandRecovery, error) {
	const q = `SELECT recovery_no, inland_ref, net_amount, reserve_amount, approved_flag, surveyor_ref
		FROM qnm.emea_inland_recovery WHERE net_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRecoveryByNetAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRecovery
	for rows.Next() {
		var r EmeaInlandRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.InlandRef, &r.NetAmount, &r.ReserveAmount, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

