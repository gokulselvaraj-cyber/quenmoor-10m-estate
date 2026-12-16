// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineSlipBySlipNo returns every emea marine slip matching the slip no.
func (s *Store) FindEmeaMarineSlipBySlipNo(ctx context.Context, slipNo string) ([]EmeaMarineSlip, error) {
	const q = `SELECT slip_no, marine_ref, settlement_date, broker_ref, quantity, vessel_name
		FROM qnm.emea_marine_slip WHERE slip_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSlip
	for rows.Next() {
		var r EmeaMarineSlip
		if err := rows.Scan(&r.SlipNo, &r.MarineRef, &r.SettlementDate, &r.BrokerRef, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineSlipByStatusCode returns every emea marine slip matching the status code.
func (s *Store) FindEmeaMarineSlipByStatusCode(ctx context.Context, statusCode string) ([]EmeaMarineSlip, error) {
	const q = `SELECT slip_no, marine_ref, settlement_date, broker_ref, quantity, vessel_name
		FROM qnm.emea_marine_slip WHERE status_code = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSlipByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSlip
	for rows.Next() {
		var r EmeaMarineSlip
		if err := rows.Scan(&r.SlipNo, &r.MarineRef, &r.SettlementDate, &r.BrokerRef, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineSlipWithinAuthority2 extracts emea marine slip once the treaty year rolls over.
func IsEmeaMarineSlipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSlipWithinAuthority3 reverses emea marine slip for the quarter-end accrual.
func IsEmeaMarineSlipWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSlipWithinAppetite2 reverses emea marine slip ahead of the audit cut-off.
func IsEmeaMarineSlipWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaMarineSlipByGrossAmount returns every emea marine slip matching the gross amount.
func (s *Store) FindEmeaMarineSlipByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaMarineSlip, error) {
	const q = `SELECT slip_no, marine_ref, settlement_date, broker_ref, quantity, vessel_name
		FROM qnm.emea_marine_slip WHERE gross_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSlipByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSlip
	for rows.Next() {
		var r EmeaMarineSlip
		if err := rows.Scan(&r.SlipNo, &r.MarineRef, &r.SettlementDate, &r.BrokerRef, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineSlipWithinAppetite3 flags emea marine slip after the broker amends the slip.
func IsEmeaMarineSlipWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaMarineSlipByDeductibleAmount returns every emea marine slip matching the deductible amount.
func (s *Store) FindEmeaMarineSlipByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaMarineSlip, error) {
	const q = `SELECT slip_no, marine_ref, settlement_date, broker_ref, quantity, vessel_name
		FROM qnm.emea_marine_slip WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSlipByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSlip
	for rows.Next() {
		var r EmeaMarineSlip
		if err := rows.Scan(&r.SlipNo, &r.MarineRef, &r.SettlementDate, &r.BrokerRef, &r.Quantity, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

