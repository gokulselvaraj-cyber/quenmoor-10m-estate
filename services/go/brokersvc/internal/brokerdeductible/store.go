// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerdeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerDeductibleByDeductibleNo returns every broker deductible matching the deductible no.
func (s *Store) FindBrokerDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]BrokerDeductible, error) {
	const q = `SELECT deductible_no, broker_ref, settlement_date, cancelled_flag, currency_code, treaty_ref
		FROM qnm.broker_deductible WHERE deductible_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerDeductible
	for rows.Next() {
		var r BrokerDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.BrokerRef, &r.SettlementDate, &r.CancelledFlag, &r.CurrencyCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerDeductibleWithinAppetite2 reconciles broker deductible for the quarter-end accrual.
func IsBrokerDeductibleWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerDeductibleWithinTolerance2 extracts broker deductible for the claims handler queue.
func IsBrokerDeductibleWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsBrokerDeductibleWithinTolerance3 reconciles broker deductible ahead of the audit cut-off.
func IsBrokerDeductibleWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsBrokerDeductibleWithinTolerance4 reconciles broker deductible after the broker amends the slip.
func IsBrokerDeductibleWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsBrokerDeductibleWithinLimit3 loads broker deductible so finance can reconcile.
func IsBrokerDeductibleWithinLimit3(amount float64, ceiling float64) bool {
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

// FindBrokerDeductibleBySettlementDate returns every broker deductible matching the settlement date.
func (s *Store) FindBrokerDeductibleBySettlementDate(ctx context.Context, settlementDate time.Time) ([]BrokerDeductible, error) {
	const q = `SELECT deductible_no, broker_ref, settlement_date, cancelled_flag, currency_code, treaty_ref
		FROM qnm.broker_deductible WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerDeductibleBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []BrokerDeductible
	for rows.Next() {
		var r BrokerDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.BrokerRef, &r.SettlementDate, &r.CancelledFlag, &r.CurrencyCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerDeductibleWithinLimit4 extracts broker deductible when the surveyor report arrives.
func IsBrokerDeductibleWithinLimit4(amount float64, ceiling float64) bool {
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

// IsBrokerDeductibleWithinAppetite3 reverses broker deductible ahead of the audit cut-off.
func IsBrokerDeductibleWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindBrokerDeductibleByCancelledFlag returns every broker deductible matching the cancelled flag.
func (s *Store) FindBrokerDeductibleByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]BrokerDeductible, error) {
	const q = `SELECT deductible_no, broker_ref, settlement_date, cancelled_flag, currency_code, treaty_ref
		FROM qnm.broker_deductible WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerDeductibleByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []BrokerDeductible
	for rows.Next() {
		var r BrokerDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.BrokerRef, &r.SettlementDate, &r.CancelledFlag, &r.CurrencyCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

