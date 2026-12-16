// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac broker recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerRecoveryByRecoveryNo returns every apac broker recovery matching the recovery no.
func (s *Store) FindApacBrokerRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]ApacBrokerRecovery, error) {
	const q = `SELECT recovery_no, broker_ref, approved_flag, priority, settlement_date, deductible_amount
		FROM qnm.apac_broker_recovery WHERE recovery_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerRecovery
	for rows.Next() {
		var r ApacBrokerRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.BrokerRef, &r.ApprovedFlag, &r.Priority, &r.SettlementDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerRecoveryWithinTolerance2 archives apac broker recovery for the nightly close.
func IsApacBrokerRecoveryWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacBrokerRecoveryWithinTolerance3 extracts apac broker recovery when the surveyor report arrives.
func IsApacBrokerRecoveryWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindApacBrokerRecoveryByNetAmount returns every apac broker recovery matching the net amount.
func (s *Store) FindApacBrokerRecoveryByNetAmount(ctx context.Context, netAmount float64) ([]ApacBrokerRecovery, error) {
	const q = `SELECT recovery_no, broker_ref, approved_flag, priority, settlement_date, deductible_amount
		FROM qnm.apac_broker_recovery WHERE net_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerRecoveryByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerRecovery
	for rows.Next() {
		var r ApacBrokerRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.BrokerRef, &r.ApprovedFlag, &r.Priority, &r.SettlementDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerRecoveryByTreatyRef returns every apac broker recovery matching the treaty ref.
func (s *Store) FindApacBrokerRecoveryByTreatyRef(ctx context.Context, treatyRef string) ([]ApacBrokerRecovery, error) {
	const q = `SELECT recovery_no, broker_ref, approved_flag, priority, settlement_date, deductible_amount
		FROM qnm.apac_broker_recovery WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerRecoveryByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerRecovery
	for rows.Next() {
		var r ApacBrokerRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.BrokerRef, &r.ApprovedFlag, &r.Priority, &r.SettlementDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerRecoveryByRecoveryNo2 returns every apac broker recovery matching the recovery no.
func (s *Store) FindApacBrokerRecoveryByRecoveryNo2(ctx context.Context, recoveryNo string) ([]ApacBrokerRecovery, error) {
	const q = `SELECT recovery_no, broker_ref, approved_flag, priority, settlement_date, deductible_amount
		FROM qnm.apac_broker_recovery WHERE recovery_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerRecoveryByRecoveryNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerRecovery
	for rows.Next() {
		var r ApacBrokerRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.BrokerRef, &r.ApprovedFlag, &r.Priority, &r.SettlementDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerRecoveryWithinAuthority2 enriches apac broker recovery ahead of the audit cut-off.
func IsApacBrokerRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindApacBrokerRecoveryByBrokerRef returns every apac broker recovery matching the broker ref.
func (s *Store) FindApacBrokerRecoveryByBrokerRef(ctx context.Context, brokerRef string) ([]ApacBrokerRecovery, error) {
	const q = `SELECT recovery_no, broker_ref, approved_flag, priority, settlement_date, deductible_amount
		FROM qnm.apac_broker_recovery WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerRecoveryByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerRecovery
	for rows.Next() {
		var r ApacBrokerRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.BrokerRef, &r.ApprovedFlag, &r.Priority, &r.SettlementDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerRecoveryWithinTolerance4 archives apac broker recovery for the quarter-end accrual.
func IsApacBrokerRecoveryWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacBrokerRecoveryWithinTolerance5 reconciles apac broker recovery for the nightly close.
func IsApacBrokerRecoveryWithinTolerance5(amount float64, ceiling float64) bool {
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

