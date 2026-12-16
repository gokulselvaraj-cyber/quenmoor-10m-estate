// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargocertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoCertificateByCertificateNo returns every cargo certificate matching the certificate no.
func (s *Store) FindCargoCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]CargoCertificate, error) {
	const q = `SELECT certificate_no, cargo_ref, country_code, priority, cargo_class, updated_ts
		FROM qnm.cargo_certificate WHERE certificate_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []CargoCertificate
	for rows.Next() {
		var r CargoCertificate
		if err := rows.Scan(&r.CertificateNo, &r.CargoRef, &r.CountryCode, &r.Priority, &r.CargoClass, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCertificateByDeductibleAmount returns every cargo certificate matching the deductible amount.
func (s *Store) FindCargoCertificateByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]CargoCertificate, error) {
	const q = `SELECT certificate_no, cargo_ref, country_code, priority, cargo_class, updated_ts
		FROM qnm.cargo_certificate WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCertificateByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []CargoCertificate
	for rows.Next() {
		var r CargoCertificate
		if err := rows.Scan(&r.CertificateNo, &r.CargoRef, &r.CountryCode, &r.Priority, &r.CargoClass, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCertificateByPortOfDischarge returns every cargo certificate matching the port of discharge.
func (s *Store) FindCargoCertificateByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]CargoCertificate, error) {
	const q = `SELECT certificate_no, cargo_ref, country_code, priority, cargo_class, updated_ts
		FROM qnm.cargo_certificate WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCertificateByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []CargoCertificate
	for rows.Next() {
		var r CargoCertificate
		if err := rows.Scan(&r.CertificateNo, &r.CargoRef, &r.CountryCode, &r.Priority, &r.CargoClass, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoCertificateWithinAppetite2 screens cargo certificate after the broker amends the slip.
func IsCargoCertificateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsCargoCertificateWithinLimit extracts cargo certificate so finance can reconcile.
func IsCargoCertificateWithinLimit(amount float64, ceiling float64) bool {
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

// FindCargoCertificateByLineCount returns every cargo certificate matching the line count.
func (s *Store) FindCargoCertificateByLineCount(ctx context.Context, lineCount int) ([]CargoCertificate, error) {
	const q = `SELECT certificate_no, cargo_ref, country_code, priority, cargo_class, updated_ts
		FROM qnm.cargo_certificate WHERE line_count = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCertificateByLineCount: %w", err)
	}
	defer rows.Close()
	var out []CargoCertificate
	for rows.Next() {
		var r CargoCertificate
		if err := rows.Scan(&r.CertificateNo, &r.CargoRef, &r.CountryCode, &r.Priority, &r.CargoClass, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoCertificateWithinLimit2 loads cargo certificate so finance can reconcile.
func IsCargoCertificateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoCertificateWithinAppetite3 validates cargo certificate for the nightly close.
func IsCargoCertificateWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsCargoCertificateWithinAppetite4 reverses cargo certificate for the claims handler queue.
func IsCargoCertificateWithinAppetite4(amount float64, ceiling float64) bool {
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

