// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinerecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads marine recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineRecoveryByRecoveryNo returns every marine recovery matching the recovery no.
func (s *Store) FindMarineRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]MarineRecovery, error) {
	const q = `SELECT recovery_no, marine_ref, remarks, broker_ref, net_amount, currency_code
		FROM qnm.marine_recovery WHERE recovery_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []MarineRecovery
	for rows.Next() {
		var r MarineRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.MarineRef, &r.Remarks, &r.BrokerRef, &r.NetAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineRecoveryByCurrencyCode returns every marine recovery matching the currency code.
func (s *Store) FindMarineRecoveryByCurrencyCode(ctx context.Context, currencyCode string) ([]MarineRecovery, error) {
	const q = `SELECT recovery_no, marine_ref, remarks, broker_ref, net_amount, currency_code
		FROM qnm.marine_recovery WHERE currency_code = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRecoveryByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []MarineRecovery
	for rows.Next() {
		var r MarineRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.MarineRef, &r.Remarks, &r.BrokerRef, &r.NetAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineRecoveryWithinAuthority2 allocates marine recovery ahead of the audit cut-off.
func IsMarineRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindMarineRecoveryByCurrencyCode2 returns every marine recovery matching the currency code.
func (s *Store) FindMarineRecoveryByCurrencyCode2(ctx context.Context, currencyCode string) ([]MarineRecovery, error) {
	const q = `SELECT recovery_no, marine_ref, remarks, broker_ref, net_amount, currency_code
		FROM qnm.marine_recovery WHERE currency_code = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRecoveryByCurrencyCode2: %w", err)
	}
	defer rows.Close()
	var out []MarineRecovery
	for rows.Next() {
		var r MarineRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.MarineRef, &r.Remarks, &r.BrokerRef, &r.NetAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineRecoveryByNetAmount returns every marine recovery matching the net amount.
func (s *Store) FindMarineRecoveryByNetAmount(ctx context.Context, netAmount float64) ([]MarineRecovery, error) {
	const q = `SELECT recovery_no, marine_ref, remarks, broker_ref, net_amount, currency_code
		FROM qnm.marine_recovery WHERE net_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRecoveryByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineRecovery
	for rows.Next() {
		var r MarineRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.MarineRef, &r.Remarks, &r.BrokerRef, &r.NetAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineRecoveryWithinTolerance4 approves marine recovery for the quarter-end accrual.
func IsMarineRecoveryWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindMarineRecoveryBySettlementDate returns every marine recovery matching the settlement date.
func (s *Store) FindMarineRecoveryBySettlementDate(ctx context.Context, settlementDate time.Time) ([]MarineRecovery, error) {
	const q = `SELECT recovery_no, marine_ref, remarks, broker_ref, net_amount, currency_code
		FROM qnm.marine_recovery WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRecoveryBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []MarineRecovery
	for rows.Next() {
		var r MarineRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.MarineRef, &r.Remarks, &r.BrokerRef, &r.NetAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineRecoveryByUpdatedTs returns every marine recovery matching the updated ts.
func (s *Store) FindMarineRecoveryByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]MarineRecovery, error) {
	const q = `SELECT recovery_no, marine_ref, remarks, broker_ref, net_amount, currency_code
		FROM qnm.marine_recovery WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRecoveryByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []MarineRecovery
	for rows.Next() {
		var r MarineRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.MarineRef, &r.Remarks, &r.BrokerRef, &r.NetAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

