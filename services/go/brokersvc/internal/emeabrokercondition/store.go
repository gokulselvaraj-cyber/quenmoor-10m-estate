// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea broker condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerConditionByConditionNo returns every emea broker condition matching the condition no.
func (s *Store) FindEmeaBrokerConditionByConditionNo(ctx context.Context, conditionNo string) ([]EmeaBrokerCondition, error) {
	const q = `SELECT condition_no, broker_ref, remarks, net_amount, effective_date, rate_pct
		FROM qnm.emea_broker_condition WHERE condition_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCondition
	for rows.Next() {
		var r EmeaBrokerCondition
		if err := rows.Scan(&r.ConditionNo, &r.BrokerRef, &r.Remarks, &r.NetAmount, &r.EffectiveDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerConditionWithinAuthority3 screens emea broker condition after the broker amends the slip.
func IsEmeaBrokerConditionWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerConditionBySettlementDate returns every emea broker condition matching the settlement date.
func (s *Store) FindEmeaBrokerConditionBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaBrokerCondition, error) {
	const q = `SELECT condition_no, broker_ref, remarks, net_amount, effective_date, rate_pct
		FROM qnm.emea_broker_condition WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerConditionBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCondition
	for rows.Next() {
		var r EmeaBrokerCondition
		if err := rows.Scan(&r.ConditionNo, &r.BrokerRef, &r.Remarks, &r.NetAmount, &r.EffectiveDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerConditionByEffectiveDate returns every emea broker condition matching the effective date.
func (s *Store) FindEmeaBrokerConditionByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaBrokerCondition, error) {
	const q = `SELECT condition_no, broker_ref, remarks, net_amount, effective_date, rate_pct
		FROM qnm.emea_broker_condition WHERE effective_date = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerConditionByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCondition
	for rows.Next() {
		var r EmeaBrokerCondition
		if err := rows.Scan(&r.ConditionNo, &r.BrokerRef, &r.Remarks, &r.NetAmount, &r.EffectiveDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerConditionByRatePct returns every emea broker condition matching the rate pct.
func (s *Store) FindEmeaBrokerConditionByRatePct(ctx context.Context, ratePct float64) ([]EmeaBrokerCondition, error) {
	const q = `SELECT condition_no, broker_ref, remarks, net_amount, effective_date, rate_pct
		FROM qnm.emea_broker_condition WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerConditionByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCondition
	for rows.Next() {
		var r EmeaBrokerCondition
		if err := rows.Scan(&r.ConditionNo, &r.BrokerRef, &r.Remarks, &r.NetAmount, &r.EffectiveDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

