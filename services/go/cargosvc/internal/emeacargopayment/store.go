// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargopayment

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea cargo payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoPaymentByPaymentNo returns every emea cargo payment matching the payment no.
func (s *Store) FindEmeaCargoPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]EmeaCargoPayment, error) {
	const q = `SELECT payment_no, cargo_ref, insured_name, currency_code, expiry_date, lien_flag
		FROM qnm.emea_cargo_payment WHERE payment_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPayment
	for rows.Next() {
		var r EmeaCargoPayment
		if err := rows.Scan(&r.PaymentNo, &r.CargoRef, &r.InsuredName, &r.CurrencyCode, &r.ExpiryDate, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoPaymentByVoyageRef returns every emea cargo payment matching the voyage ref.
func (s *Store) FindEmeaCargoPaymentByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaCargoPayment, error) {
	const q = `SELECT payment_no, cargo_ref, insured_name, currency_code, expiry_date, lien_flag
		FROM qnm.emea_cargo_payment WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPaymentByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPayment
	for rows.Next() {
		var r EmeaCargoPayment
		if err := rows.Scan(&r.PaymentNo, &r.CargoRef, &r.InsuredName, &r.CurrencyCode, &r.ExpiryDate, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoPaymentByUpdatedTs returns every emea cargo payment matching the updated ts.
func (s *Store) FindEmeaCargoPaymentByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaCargoPayment, error) {
	const q = `SELECT payment_no, cargo_ref, insured_name, currency_code, expiry_date, lien_flag
		FROM qnm.emea_cargo_payment WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPaymentByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPayment
	for rows.Next() {
		var r EmeaCargoPayment
		if err := rows.Scan(&r.PaymentNo, &r.CargoRef, &r.InsuredName, &r.CurrencyCode, &r.ExpiryDate, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoPaymentByPaymentNo2 returns every emea cargo payment matching the payment no.
func (s *Store) FindEmeaCargoPaymentByPaymentNo2(ctx context.Context, paymentNo string) ([]EmeaCargoPayment, error) {
	const q = `SELECT payment_no, cargo_ref, insured_name, currency_code, expiry_date, lien_flag
		FROM qnm.emea_cargo_payment WHERE payment_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPaymentByPaymentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPayment
	for rows.Next() {
		var r EmeaCargoPayment
		if err := rows.Scan(&r.PaymentNo, &r.CargoRef, &r.InsuredName, &r.CurrencyCode, &r.ExpiryDate, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

