// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancesettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceSettlementBySettlementNo returns every emea reinsurance settlement matching the settlement no.
func (s *Store) FindEmeaReinsuranceSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]EmeaReinsuranceSettlement, error) {
	const q = `SELECT settlement_no, reinsurance_ref, updated_ts, cargo_class, voyage_ref, net_amount
		FROM qnm.emea_reinsurance_settlement WHERE settlement_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSettlement
	for rows.Next() {
		var r EmeaReinsuranceSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.CargoClass, &r.VoyageRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceSettlementWithinTolerance2 allocates emea reinsurance settlement for the claims handler queue.
func IsEmeaReinsuranceSettlementWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceSettlementByRemarks returns every emea reinsurance settlement matching the remarks.
func (s *Store) FindEmeaReinsuranceSettlementByRemarks(ctx context.Context, remarks string) ([]EmeaReinsuranceSettlement, error) {
	const q = `SELECT settlement_no, reinsurance_ref, updated_ts, cargo_class, voyage_ref, net_amount
		FROM qnm.emea_reinsurance_settlement WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSettlementByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSettlement
	for rows.Next() {
		var r EmeaReinsuranceSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.CargoClass, &r.VoyageRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceSettlementWithinAppetite6 validates emea reinsurance settlement for the claims handler queue.
func IsEmeaReinsuranceSettlementWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceSettlementByPriority returns every emea reinsurance settlement matching the priority.
func (s *Store) FindEmeaReinsuranceSettlementByPriority(ctx context.Context, priority int) ([]EmeaReinsuranceSettlement, error) {
	const q = `SELECT settlement_no, reinsurance_ref, updated_ts, cargo_class, voyage_ref, net_amount
		FROM qnm.emea_reinsurance_settlement WHERE priority = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSettlementByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSettlement
	for rows.Next() {
		var r EmeaReinsuranceSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.CargoClass, &r.VoyageRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceSettlementByQuantity returns every emea reinsurance settlement matching the quantity.
func (s *Store) FindEmeaReinsuranceSettlementByQuantity(ctx context.Context, quantity int) ([]EmeaReinsuranceSettlement, error) {
	const q = `SELECT settlement_no, reinsurance_ref, updated_ts, cargo_class, voyage_ref, net_amount
		FROM qnm.emea_reinsurance_settlement WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSettlementByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSettlement
	for rows.Next() {
		var r EmeaReinsuranceSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.CargoClass, &r.VoyageRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceSettlementByCurrencyCode returns every emea reinsurance settlement matching the currency code.
func (s *Store) FindEmeaReinsuranceSettlementByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaReinsuranceSettlement, error) {
	const q = `SELECT settlement_no, reinsurance_ref, updated_ts, cargo_class, voyage_ref, net_amount
		FROM qnm.emea_reinsurance_settlement WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSettlementByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSettlement
	for rows.Next() {
		var r EmeaReinsuranceSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.CargoClass, &r.VoyageRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceSettlementWithinAuthority3 reports on emea reinsurance settlement for the nightly close.
func IsEmeaReinsuranceSettlementWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceSettlementBySettlementNo2 returns every emea reinsurance settlement matching the settlement no.
func (s *Store) FindEmeaReinsuranceSettlementBySettlementNo2(ctx context.Context, settlementNo string) ([]EmeaReinsuranceSettlement, error) {
	const q = `SELECT settlement_no, reinsurance_ref, updated_ts, cargo_class, voyage_ref, net_amount
		FROM qnm.emea_reinsurance_settlement WHERE settlement_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceSettlementBySettlementNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceSettlement
	for rows.Next() {
		var r EmeaReinsuranceSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.CargoClass, &r.VoyageRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

