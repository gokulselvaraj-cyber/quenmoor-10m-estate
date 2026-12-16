// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetpayment

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea fleet payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetPaymentByPaymentNo returns every emea fleet payment matching the payment no.
func (s *Store) FindEmeaFleetPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]EmeaFleetPayment, error) {
	const q = `SELECT payment_no, fleet_ref, lien_flag, line_count, cargo_class, priority
		FROM qnm.emea_fleet_payment WHERE payment_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPayment
	for rows.Next() {
		var r EmeaFleetPayment
		if err := rows.Scan(&r.PaymentNo, &r.FleetRef, &r.LienFlag, &r.LineCount, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetPaymentByPriority returns every emea fleet payment matching the priority.
func (s *Store) FindEmeaFleetPaymentByPriority(ctx context.Context, priority int) ([]EmeaFleetPayment, error) {
	const q = `SELECT payment_no, fleet_ref, lien_flag, line_count, cargo_class, priority
		FROM qnm.emea_fleet_payment WHERE priority = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPaymentByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPayment
	for rows.Next() {
		var r EmeaFleetPayment
		if err := rows.Scan(&r.PaymentNo, &r.FleetRef, &r.LienFlag, &r.LineCount, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

