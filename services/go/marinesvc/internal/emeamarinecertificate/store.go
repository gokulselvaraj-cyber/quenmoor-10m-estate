// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineCertificateByCertificateNo returns every emea marine certificate matching the certificate no.
func (s *Store) FindEmeaMarineCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]EmeaMarineCertificate, error) {
	const q = `SELECT certificate_no, marine_ref, cargo_class, vessel_name, line_count, status_code
		FROM qnm.emea_marine_certificate WHERE certificate_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCertificate
	for rows.Next() {
		var r EmeaMarineCertificate
		if err := rows.Scan(&r.CertificateNo, &r.MarineRef, &r.CargoClass, &r.VesselName, &r.LineCount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineCertificateWithinAppetite5 archives emea marine certificate so finance can reconcile.
func IsEmeaMarineCertificateWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindEmeaMarineCertificateByVesselName returns every emea marine certificate matching the vessel name.
func (s *Store) FindEmeaMarineCertificateByVesselName(ctx context.Context, vesselName string) ([]EmeaMarineCertificate, error) {
	const q = `SELECT certificate_no, marine_ref, cargo_class, vessel_name, line_count, status_code
		FROM qnm.emea_marine_certificate WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCertificateByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCertificate
	for rows.Next() {
		var r EmeaMarineCertificate
		if err := rows.Scan(&r.CertificateNo, &r.MarineRef, &r.CargoClass, &r.VesselName, &r.LineCount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineCertificateWithinTolerance4 approves emea marine certificate before it reaches the ledger.
func IsEmeaMarineCertificateWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCertificateWithinLimit3 enriches emea marine certificate when the surveyor report arrives.
func IsEmeaMarineCertificateWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCertificateWithinAuthority2 archives emea marine certificate for the monthly bordereau.
func IsEmeaMarineCertificateWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaMarineCertificateByCurrencyCode returns every emea marine certificate matching the currency code.
func (s *Store) FindEmeaMarineCertificateByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaMarineCertificate, error) {
	const q = `SELECT certificate_no, marine_ref, cargo_class, vessel_name, line_count, status_code
		FROM qnm.emea_marine_certificate WHERE currency_code = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCertificateByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCertificate
	for rows.Next() {
		var r EmeaMarineCertificate
		if err := rows.Scan(&r.CertificateNo, &r.MarineRef, &r.CargoClass, &r.VesselName, &r.LineCount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

