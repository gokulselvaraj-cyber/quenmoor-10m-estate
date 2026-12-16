// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea cargo commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoCommissionByCommissionNo returns every emea cargo commission matching the commission no.
func (s *Store) FindEmeaCargoCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]EmeaCargoCommission, error) {
	const q = `SELECT commission_no, cargo_ref, port_of_loading, gross_weight_kg, net_amount, line_count
		FROM qnm.emea_cargo_commission WHERE commission_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCommission
	for rows.Next() {
		var r EmeaCargoCommission
		if err := rows.Scan(&r.CommissionNo, &r.CargoRef, &r.PortOfLoading, &r.GrossWeightKg, &r.NetAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoCommissionBySettlementDate returns every emea cargo commission matching the settlement date.
func (s *Store) FindEmeaCargoCommissionBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaCargoCommission, error) {
	const q = `SELECT commission_no, cargo_ref, port_of_loading, gross_weight_kg, net_amount, line_count
		FROM qnm.emea_cargo_commission WHERE settlement_date = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCommissionBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCommission
	for rows.Next() {
		var r EmeaCargoCommission
		if err := rows.Scan(&r.CommissionNo, &r.CargoRef, &r.PortOfLoading, &r.GrossWeightKg, &r.NetAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoCommissionWithinTolerance3 recalculates emea cargo commission when the vessel changes flag.
func IsEmeaCargoCommissionWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaCargoCommissionByCommissionNo2 returns every emea cargo commission matching the commission no.
func (s *Store) FindEmeaCargoCommissionByCommissionNo2(ctx context.Context, commissionNo string) ([]EmeaCargoCommission, error) {
	const q = `SELECT commission_no, cargo_ref, port_of_loading, gross_weight_kg, net_amount, line_count
		FROM qnm.emea_cargo_commission WHERE commission_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCommissionByCommissionNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCommission
	for rows.Next() {
		var r EmeaCargoCommission
		if err := rows.Scan(&r.CommissionNo, &r.CargoRef, &r.PortOfLoading, &r.GrossWeightKg, &r.NetAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

