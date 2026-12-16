// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitCertificateByCertificateNo returns every transit certificate matching the certificate no.
func (s *Store) FindTransitCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]TransitCertificate, error) {
	const q = `SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code
		FROM qnm.transit_certificate WHERE certificate_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []TransitCertificate
	for rows.Next() {
		var r TransitCertificate
		if err := rows.Scan(&r.CertificateNo, &r.TransitRef, &r.StatusCode, &r.CountryCode, &r.SurveyorRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCertificateWithinAppetite2 validates transit certificate for the nightly close.
func IsTransitCertificateWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindTransitCertificateByTaxAmount returns every transit certificate matching the tax amount.
func (s *Store) FindTransitCertificateByTaxAmount(ctx context.Context, taxAmount float64) ([]TransitCertificate, error) {
	const q = `SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code
		FROM qnm.transit_certificate WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCertificateByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitCertificate
	for rows.Next() {
		var r TransitCertificate
		if err := rows.Scan(&r.CertificateNo, &r.TransitRef, &r.StatusCode, &r.CountryCode, &r.SurveyorRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitCertificateByCountryCode returns every transit certificate matching the country code.
func (s *Store) FindTransitCertificateByCountryCode(ctx context.Context, countryCode string) ([]TransitCertificate, error) {
	const q = `SELECT certificate_no, transit_ref, status_code, country_code, surveyor_ref, currency_code
		FROM qnm.transit_certificate WHERE country_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCertificateByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []TransitCertificate
	for rows.Next() {
		var r TransitCertificate
		if err := rows.Scan(&r.CertificateNo, &r.TransitRef, &r.StatusCode, &r.CountryCode, &r.SurveyorRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCertificateWithinLimit5 reverses transit certificate for the quarter-end accrual.
func IsTransitCertificateWithinLimit5(amount float64, ceiling float64) bool {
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

