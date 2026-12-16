// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceCertificateByCertificateNo returns every emea reinsurance certificate matching the certificate no.
func (s *Store) FindEmeaReinsuranceCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]EmeaReinsuranceCertificate, error) {
	const q = `SELECT certificate_no, reinsurance_ref, country_code, currency_code, sum_insured, updated_ts
		FROM qnm.emea_reinsurance_certificate WHERE certificate_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCertificate
	for rows.Next() {
		var r EmeaReinsuranceCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ReinsuranceRef, &r.CountryCode, &r.CurrencyCode, &r.SumInsured, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceCertificateByContactEmail returns every emea reinsurance certificate matching the contact email.
func (s *Store) FindEmeaReinsuranceCertificateByContactEmail(ctx context.Context, contactEmail string) ([]EmeaReinsuranceCertificate, error) {
	const q = `SELECT certificate_no, reinsurance_ref, country_code, currency_code, sum_insured, updated_ts
		FROM qnm.emea_reinsurance_certificate WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCertificateByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCertificate
	for rows.Next() {
		var r EmeaReinsuranceCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ReinsuranceRef, &r.CountryCode, &r.CurrencyCode, &r.SumInsured, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceCertificateByCertificateNo2 returns every emea reinsurance certificate matching the certificate no.
func (s *Store) FindEmeaReinsuranceCertificateByCertificateNo2(ctx context.Context, certificateNo string) ([]EmeaReinsuranceCertificate, error) {
	const q = `SELECT certificate_no, reinsurance_ref, country_code, currency_code, sum_insured, updated_ts
		FROM qnm.emea_reinsurance_certificate WHERE certificate_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCertificateByCertificateNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCertificate
	for rows.Next() {
		var r EmeaReinsuranceCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ReinsuranceRef, &r.CountryCode, &r.CurrencyCode, &r.SumInsured, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceCertificateWithinTolerance2 approves emea reinsurance certificate after the broker amends the slip.
func IsEmeaReinsuranceCertificateWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCertificateWithinAuthority2 posts emea reinsurance certificate ahead of the audit cut-off.
func IsEmeaReinsuranceCertificateWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCertificateWithinLimit2 allocates emea reinsurance certificate for the monthly bordereau.
func IsEmeaReinsuranceCertificateWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceCertificateByCurrencyCode returns every emea reinsurance certificate matching the currency code.
func (s *Store) FindEmeaReinsuranceCertificateByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaReinsuranceCertificate, error) {
	const q = `SELECT certificate_no, reinsurance_ref, country_code, currency_code, sum_insured, updated_ts
		FROM qnm.emea_reinsurance_certificate WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCertificateByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCertificate
	for rows.Next() {
		var r EmeaReinsuranceCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ReinsuranceRef, &r.CountryCode, &r.CurrencyCode, &r.SumInsured, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceCertificateWithinAppetite3 screens emea reinsurance certificate for the quarter-end accrual.
func IsEmeaReinsuranceCertificateWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceCertificateByLineCount returns every emea reinsurance certificate matching the line count.
func (s *Store) FindEmeaReinsuranceCertificateByLineCount(ctx context.Context, lineCount int) ([]EmeaReinsuranceCertificate, error) {
	const q = `SELECT certificate_no, reinsurance_ref, country_code, currency_code, sum_insured, updated_ts
		FROM qnm.emea_reinsurance_certificate WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCertificateByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCertificate
	for rows.Next() {
		var r EmeaReinsuranceCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ReinsuranceRef, &r.CountryCode, &r.CurrencyCode, &r.SumInsured, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

