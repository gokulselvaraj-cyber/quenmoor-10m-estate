// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandcertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandCertificateByCertificateNo returns every emea inland certificate matching the certificate no.
func (s *Store) FindEmeaInlandCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]EmeaInlandCertificate, error) {
	const q = `SELECT certificate_no, inland_ref, gross_amount, voyage_ref, deductible_amount, currency_code
		FROM qnm.emea_inland_certificate WHERE certificate_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCertificate
	for rows.Next() {
		var r EmeaInlandCertificate
		if err := rows.Scan(&r.CertificateNo, &r.InlandRef, &r.GrossAmount, &r.VoyageRef, &r.DeductibleAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandCertificateWithinLimit3 posts emea inland certificate so finance can reconcile.
func IsEmeaInlandCertificateWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCertificateWithinAuthority5 loads emea inland certificate after the broker amends the slip.
func IsEmeaInlandCertificateWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaInlandCertificateByPerilCode returns every emea inland certificate matching the peril code.
func (s *Store) FindEmeaInlandCertificateByPerilCode(ctx context.Context, perilCode string) ([]EmeaInlandCertificate, error) {
	const q = `SELECT certificate_no, inland_ref, gross_amount, voyage_ref, deductible_amount, currency_code
		FROM qnm.emea_inland_certificate WHERE peril_code = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCertificateByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCertificate
	for rows.Next() {
		var r EmeaInlandCertificate
		if err := rows.Scan(&r.CertificateNo, &r.InlandRef, &r.GrossAmount, &r.VoyageRef, &r.DeductibleAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

