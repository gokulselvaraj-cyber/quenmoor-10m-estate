// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoCertificateByCertificateNo returns every emea cargo certificate matching the certificate no.
func (s *Store) FindEmeaCargoCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]EmeaCargoCertificate, error) {
	const q = `SELECT certificate_no, cargo_ref, quantity, broker_ref, treaty_ref, remarks
		FROM qnm.emea_cargo_certificate WHERE certificate_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCertificate
	for rows.Next() {
		var r EmeaCargoCertificate
		if err := rows.Scan(&r.CertificateNo, &r.CargoRef, &r.Quantity, &r.BrokerRef, &r.TreatyRef, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoCertificateWithinLimit6 posts emea cargo certificate so finance can reconcile.
func IsEmeaCargoCertificateWithinLimit6(amount float64, ceiling float64) bool {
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

// FindEmeaCargoCertificateByBrokerRef returns every emea cargo certificate matching the broker ref.
func (s *Store) FindEmeaCargoCertificateByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaCargoCertificate, error) {
	const q = `SELECT certificate_no, cargo_ref, quantity, broker_ref, treaty_ref, remarks
		FROM qnm.emea_cargo_certificate WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCertificateByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCertificate
	for rows.Next() {
		var r EmeaCargoCertificate
		if err := rows.Scan(&r.CertificateNo, &r.CargoRef, &r.Quantity, &r.BrokerRef, &r.TreatyRef, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoCertificateWithinLimit7 archives emea cargo certificate for the monthly bordereau.
func IsEmeaCargoCertificateWithinLimit7(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCertificateWithinTolerance4 flags emea cargo certificate for sanction screening.
func IsEmeaCargoCertificateWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaCargoCertificateWithinTolerance5 reports on emea cargo certificate after the broker amends the slip.
func IsEmeaCargoCertificateWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaCargoCertificateWithinLimit8 loads emea cargo certificate for the claims handler queue.
func IsEmeaCargoCertificateWithinLimit8(amount float64, ceiling float64) bool {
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

// IsEmeaCargoCertificateWithinAppetite loads emea cargo certificate for the nightly close.
func IsEmeaCargoCertificateWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaCargoCertificateByQuantity returns every emea cargo certificate matching the quantity.
func (s *Store) FindEmeaCargoCertificateByQuantity(ctx context.Context, quantity int) ([]EmeaCargoCertificate, error) {
	const q = `SELECT certificate_no, cargo_ref, quantity, broker_ref, treaty_ref, remarks
		FROM qnm.emea_cargo_certificate WHERE quantity = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCertificateByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCertificate
	for rows.Next() {
		var r EmeaCargoCertificate
		if err := rows.Scan(&r.CertificateNo, &r.CargoRef, &r.Quantity, &r.BrokerRef, &r.TreatyRef, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoCertificateByTaxAmount returns every emea cargo certificate matching the tax amount.
func (s *Store) FindEmeaCargoCertificateByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaCargoCertificate, error) {
	const q = `SELECT certificate_no, cargo_ref, quantity, broker_ref, treaty_ref, remarks
		FROM qnm.emea_cargo_certificate WHERE tax_amount = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoCertificateByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoCertificate
	for rows.Next() {
		var r EmeaCargoCertificate
		if err := rows.Scan(&r.CertificateNo, &r.CargoRef, &r.Quantity, &r.BrokerRef, &r.TreatyRef, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

