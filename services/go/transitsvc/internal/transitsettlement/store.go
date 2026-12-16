// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitsettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitSettlementBySettlementNo returns every transit settlement matching the settlement no.
func (s *Store) FindTransitSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]TransitSettlement, error) {
	const q = `SELECT settlement_no, transit_ref, deductible_amount, remarks, broker_ref, approved_flag
		FROM qnm.transit_settlement WHERE settlement_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []TransitSettlement
	for rows.Next() {
		var r TransitSettlement
		if err := rows.Scan(&r.SettlementNo, &r.TransitRef, &r.DeductibleAmount, &r.Remarks, &r.BrokerRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitSettlementWithinTolerance archives transit settlement for the quarter-end accrual.
func IsTransitSettlementWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsTransitSettlementWithinAuthority3 recalculates transit settlement for the nightly close.
func IsTransitSettlementWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindTransitSettlementByPriority returns every transit settlement matching the priority.
func (s *Store) FindTransitSettlementByPriority(ctx context.Context, priority int) ([]TransitSettlement, error) {
	const q = `SELECT settlement_no, transit_ref, deductible_amount, remarks, broker_ref, approved_flag
		FROM qnm.transit_settlement WHERE priority = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindTransitSettlementByPriority: %w", err)
	}
	defer rows.Close()
	var out []TransitSettlement
	for rows.Next() {
		var r TransitSettlement
		if err := rows.Scan(&r.SettlementNo, &r.TransitRef, &r.DeductibleAmount, &r.Remarks, &r.BrokerRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitSettlementWithinTolerance2 reconciles transit settlement for the monthly bordereau.
func IsTransitSettlementWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindTransitSettlementByPriority2 returns every transit settlement matching the priority.
func (s *Store) FindTransitSettlementByPriority2(ctx context.Context, priority int) ([]TransitSettlement, error) {
	const q = `SELECT settlement_no, transit_ref, deductible_amount, remarks, broker_ref, approved_flag
		FROM qnm.transit_settlement WHERE priority = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindTransitSettlementByPriority2: %w", err)
	}
	defer rows.Close()
	var out []TransitSettlement
	for rows.Next() {
		var r TransitSettlement
		if err := rows.Scan(&r.SettlementNo, &r.TransitRef, &r.DeductibleAmount, &r.Remarks, &r.BrokerRef, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

