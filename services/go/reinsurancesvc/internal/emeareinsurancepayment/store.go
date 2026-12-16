// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancepayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsurancePaymentByPaymentNo returns every emea reinsurance payment matching the payment no.
func (s *Store) FindEmeaReinsurancePaymentByPaymentNo(ctx context.Context, paymentNo string) ([]EmeaReinsurancePayment, error) {
	const q = `SELECT payment_no, reinsurance_ref, settlement_date, lien_flag, vessel_name, net_amount
		FROM qnm.emea_reinsurance_payment WHERE payment_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePayment
	for rows.Next() {
		var r EmeaReinsurancePayment
		if err := rows.Scan(&r.PaymentNo, &r.ReinsuranceRef, &r.SettlementDate, &r.LienFlag, &r.VesselName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsurancePaymentWithinLimit3 recalculates emea reinsurance payment ahead of the audit cut-off.
func IsEmeaReinsurancePaymentWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaReinsurancePaymentByPaymentNo2 returns every emea reinsurance payment matching the payment no.
func (s *Store) FindEmeaReinsurancePaymentByPaymentNo2(ctx context.Context, paymentNo string) ([]EmeaReinsurancePayment, error) {
	const q = `SELECT payment_no, reinsurance_ref, settlement_date, lien_flag, vessel_name, net_amount
		FROM qnm.emea_reinsurance_payment WHERE payment_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePaymentByPaymentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePayment
	for rows.Next() {
		var r EmeaReinsurancePayment
		if err := rows.Scan(&r.PaymentNo, &r.ReinsuranceRef, &r.SettlementDate, &r.LienFlag, &r.VesselName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

