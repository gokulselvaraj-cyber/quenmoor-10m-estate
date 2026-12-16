// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoCancellationByCancellationNo returns every emea cargo cancellation matching the cancellation no.
func (s *Store) FindEmeaCargoCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]EmeaCargoCancellation, error) {
	const q = `SELECT cancellation_no, cargo_ref, insured_name, contact_email, port_of_discharge, net_amount
		FROM qnm.emea_cargo_cancellation WHERE cancellation_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCancellation
	for rows.Next() {
		var r EmeaCargoCancellation
		if err := rows.Scan(&r.CancellationNo, &r.CargoRef, &r.InsuredName, &r.ContactEmail, &r.PortOfDischarge, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoCancellationByCancellationNo2 returns every emea cargo cancellation matching the cancellation no.
func (s *Store) FindEmeaCargoCancellationByCancellationNo2(ctx context.Context, cancellationNo string) ([]EmeaCargoCancellation, error) {
	const q = `SELECT cancellation_no, cargo_ref, insured_name, contact_email, port_of_discharge, net_amount
		FROM qnm.emea_cargo_cancellation WHERE cancellation_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCancellationByCancellationNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCancellation
	for rows.Next() {
		var r EmeaCargoCancellation
		if err := rows.Scan(&r.CancellationNo, &r.CargoRef, &r.InsuredName, &r.ContactEmail, &r.PortOfDischarge, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoCancellationByInsuredName returns every emea cargo cancellation matching the insured name.
func (s *Store) FindEmeaCargoCancellationByInsuredName(ctx context.Context, insuredName string) ([]EmeaCargoCancellation, error) {
	const q = `SELECT cancellation_no, cargo_ref, insured_name, contact_email, port_of_discharge, net_amount
		FROM qnm.emea_cargo_cancellation WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCancellationByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCancellation
	for rows.Next() {
		var r EmeaCargoCancellation
		if err := rows.Scan(&r.CancellationNo, &r.CargoRef, &r.InsuredName, &r.ContactEmail, &r.PortOfDischarge, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoCancellationByCurrencyCode returns every emea cargo cancellation matching the currency code.
func (s *Store) FindEmeaCargoCancellationByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaCargoCancellation, error) {
	const q = `SELECT cancellation_no, cargo_ref, insured_name, contact_email, port_of_discharge, net_amount
		FROM qnm.emea_cargo_cancellation WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCancellationByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCancellation
	for rows.Next() {
		var r EmeaCargoCancellation
		if err := rows.Scan(&r.CancellationNo, &r.CargoRef, &r.InsuredName, &r.ContactEmail, &r.PortOfDischarge, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoCancellationByPortOfDischarge returns every emea cargo cancellation matching the port of discharge.
func (s *Store) FindEmeaCargoCancellationByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaCargoCancellation, error) {
	const q = `SELECT cancellation_no, cargo_ref, insured_name, contact_email, port_of_discharge, net_amount
		FROM qnm.emea_cargo_cancellation WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCancellationByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCancellation
	for rows.Next() {
		var r EmeaCargoCancellation
		if err := rows.Scan(&r.CancellationNo, &r.CargoRef, &r.InsuredName, &r.ContactEmail, &r.PortOfDischarge, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoCancellationByCurrencyCode2 returns every emea cargo cancellation matching the currency code.
func (s *Store) FindEmeaCargoCancellationByCurrencyCode2(ctx context.Context, currencyCode string) ([]EmeaCargoCancellation, error) {
	const q = `SELECT cancellation_no, cargo_ref, insured_name, contact_email, port_of_discharge, net_amount
		FROM qnm.emea_cargo_cancellation WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCancellationByCurrencyCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCancellation
	for rows.Next() {
		var r EmeaCargoCancellation
		if err := rows.Scan(&r.CancellationNo, &r.CargoRef, &r.InsuredName, &r.ContactEmail, &r.PortOfDischarge, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoCancellationWithinLimit reconciles emea cargo cancellation so finance can reconcile.
func IsEmeaCargoCancellationWithinLimit(amount float64, ceiling float64) bool {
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

