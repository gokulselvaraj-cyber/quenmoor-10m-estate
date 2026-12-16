// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceCarrierByCarrierNo returns every emea reinsurance carrier matching the carrier no.
func (s *Store) FindEmeaReinsuranceCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]EmeaReinsuranceCarrier, error) {
	const q = `SELECT carrier_no, reinsurance_ref, approved_flag, net_amount, reserve_amount, currency_code
		FROM qnm.emea_reinsurance_carrier WHERE carrier_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCarrier
	for rows.Next() {
		var r EmeaReinsuranceCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.NetAmount, &r.ReserveAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceCarrierByDeductibleAmount returns every emea reinsurance carrier matching the deductible amount.
func (s *Store) FindEmeaReinsuranceCarrierByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaReinsuranceCarrier, error) {
	const q = `SELECT carrier_no, reinsurance_ref, approved_flag, net_amount, reserve_amount, currency_code
		FROM qnm.emea_reinsurance_carrier WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCarrierByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCarrier
	for rows.Next() {
		var r EmeaReinsuranceCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.NetAmount, &r.ReserveAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceCarrierWithinLimit reconciles emea reinsurance carrier for the claims handler queue.
func IsEmeaReinsuranceCarrierWithinLimit(amount float64, ceiling float64) bool {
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

