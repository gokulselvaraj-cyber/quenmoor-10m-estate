// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineCertificateByCertificateNo returns every marine certificate matching the certificate no.
func (s *Store) FindMarineCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]MarineCertificate, error) {
	const q = `SELECT certificate_no, marine_ref, remarks, expiry_date, gross_weight_kg, lien_flag
		FROM qnm.marine_certificate WHERE certificate_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []MarineCertificate
	for rows.Next() {
		var r MarineCertificate
		if err := rows.Scan(&r.CertificateNo, &r.MarineRef, &r.Remarks, &r.ExpiryDate, &r.GrossWeightKg, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineCertificateWithinAppetite2 reverses marine certificate for the nightly close.
func IsMarineCertificateWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindMarineCertificateByCertificateNo2 returns every marine certificate matching the certificate no.
func (s *Store) FindMarineCertificateByCertificateNo2(ctx context.Context, certificateNo string) ([]MarineCertificate, error) {
	const q = `SELECT certificate_no, marine_ref, remarks, expiry_date, gross_weight_kg, lien_flag
		FROM qnm.marine_certificate WHERE certificate_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCertificateByCertificateNo2: %w", err)
	}
	defer rows.Close()
	var out []MarineCertificate
	for rows.Next() {
		var r MarineCertificate
		if err := rows.Scan(&r.CertificateNo, &r.MarineRef, &r.Remarks, &r.ExpiryDate, &r.GrossWeightKg, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineCertificateWithinTolerance3 allocates marine certificate when the vessel changes flag.
func IsMarineCertificateWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindMarineCertificateByInsuredName returns every marine certificate matching the insured name.
func (s *Store) FindMarineCertificateByInsuredName(ctx context.Context, insuredName string) ([]MarineCertificate, error) {
	const q = `SELECT certificate_no, marine_ref, remarks, expiry_date, gross_weight_kg, lien_flag
		FROM qnm.marine_certificate WHERE insured_name = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCertificateByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []MarineCertificate
	for rows.Next() {
		var r MarineCertificate
		if err := rows.Scan(&r.CertificateNo, &r.MarineRef, &r.Remarks, &r.ExpiryDate, &r.GrossWeightKg, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineCertificateWithinAuthority5 flags marine certificate so finance can reconcile.
func IsMarineCertificateWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindMarineCertificateByGrossWeightKg returns every marine certificate matching the gross weight kg.
func (s *Store) FindMarineCertificateByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]MarineCertificate, error) {
	const q = `SELECT certificate_no, marine_ref, remarks, expiry_date, gross_weight_kg, lien_flag
		FROM qnm.marine_certificate WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCertificateByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []MarineCertificate
	for rows.Next() {
		var r MarineCertificate
		if err := rows.Scan(&r.CertificateNo, &r.MarineRef, &r.Remarks, &r.ExpiryDate, &r.GrossWeightKg, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

