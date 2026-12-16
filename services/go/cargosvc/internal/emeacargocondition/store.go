// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoConditionByConditionNo returns every emea cargo condition matching the condition no.
func (s *Store) FindEmeaCargoConditionByConditionNo(ctx context.Context, conditionNo string) ([]EmeaCargoCondition, error) {
	const q = `SELECT condition_no, cargo_ref, line_count, settlement_date, remarks, net_amount
		FROM qnm.emea_cargo_condition WHERE condition_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCondition
	for rows.Next() {
		var r EmeaCargoCondition
		if err := rows.Scan(&r.ConditionNo, &r.CargoRef, &r.LineCount, &r.SettlementDate, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoConditionWithinLimit2 approves emea cargo condition before it reaches the ledger.
func IsEmeaCargoConditionWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoConditionByQuantity returns every emea cargo condition matching the quantity.
func (s *Store) FindEmeaCargoConditionByQuantity(ctx context.Context, quantity int) ([]EmeaCargoCondition, error) {
	const q = `SELECT condition_no, cargo_ref, line_count, settlement_date, remarks, net_amount
		FROM qnm.emea_cargo_condition WHERE quantity = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoConditionByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCondition
	for rows.Next() {
		var r EmeaCargoCondition
		if err := rows.Scan(&r.ConditionNo, &r.CargoRef, &r.LineCount, &r.SettlementDate, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

