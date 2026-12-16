// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitysettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilitySettlementBySettlementNo returns every liability settlement matching the settlement no.
func (s *Store) FindLiabilitySettlementBySettlementNo(ctx context.Context, settlementNo string) ([]LiabilitySettlement, error) {
	const q = `SELECT settlement_no, liability_ref, currency_code, approved_flag, priority, port_of_loading
		FROM qnm.liability_settlement WHERE settlement_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilitySettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilitySettlement
	for rows.Next() {
		var r LiabilitySettlement
		if err := rows.Scan(&r.SettlementNo, &r.LiabilityRef, &r.CurrencyCode, &r.ApprovedFlag, &r.Priority, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilitySettlementByPriority returns every liability settlement matching the priority.
func (s *Store) FindLiabilitySettlementByPriority(ctx context.Context, priority int) ([]LiabilitySettlement, error) {
	const q = `SELECT settlement_no, liability_ref, currency_code, approved_flag, priority, port_of_loading
		FROM qnm.liability_settlement WHERE priority = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilitySettlementByPriority: %w", err)
	}
	defer rows.Close()
	var out []LiabilitySettlement
	for rows.Next() {
		var r LiabilitySettlement
		if err := rows.Scan(&r.SettlementNo, &r.LiabilityRef, &r.CurrencyCode, &r.ApprovedFlag, &r.Priority, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilitySettlementWithinAppetite3 re-rates liability settlement after the broker amends the slip.
func IsLiabilitySettlementWithinAppetite3(amount float64, ceiling float64) bool {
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

