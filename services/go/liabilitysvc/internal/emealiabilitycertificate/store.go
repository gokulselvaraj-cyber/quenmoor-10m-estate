// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityCertificateByCertificateNo returns every emea liability certificate matching the certificate no.
func (s *Store) FindEmeaLiabilityCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]EmeaLiabilityCertificate, error) {
	const q = `SELECT certificate_no, liability_ref, approved_flag, status_code, port_of_loading, currency_code
		FROM qnm.emea_liability_certificate WHERE certificate_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCertificate
	for rows.Next() {
		var r EmeaLiabilityCertificate
		if err := rows.Scan(&r.CertificateNo, &r.LiabilityRef, &r.ApprovedFlag, &r.StatusCode, &r.PortOfLoading, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCertificateByCertificateNo2 returns every emea liability certificate matching the certificate no.
func (s *Store) FindEmeaLiabilityCertificateByCertificateNo2(ctx context.Context, certificateNo string) ([]EmeaLiabilityCertificate, error) {
	const q = `SELECT certificate_no, liability_ref, approved_flag, status_code, port_of_loading, currency_code
		FROM qnm.emea_liability_certificate WHERE certificate_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCertificateByCertificateNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCertificate
	for rows.Next() {
		var r EmeaLiabilityCertificate
		if err := rows.Scan(&r.CertificateNo, &r.LiabilityRef, &r.ApprovedFlag, &r.StatusCode, &r.PortOfLoading, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCertificateByGrossAmount returns every emea liability certificate matching the gross amount.
func (s *Store) FindEmeaLiabilityCertificateByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaLiabilityCertificate, error) {
	const q = `SELECT certificate_no, liability_ref, approved_flag, status_code, port_of_loading, currency_code
		FROM qnm.emea_liability_certificate WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCertificateByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCertificate
	for rows.Next() {
		var r EmeaLiabilityCertificate
		if err := rows.Scan(&r.CertificateNo, &r.LiabilityRef, &r.ApprovedFlag, &r.StatusCode, &r.PortOfLoading, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityCertificateWithinLimit reverses emea liability certificate when the surveyor report arrives.
func IsEmeaLiabilityCertificateWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityCertificateByContactEmail returns every emea liability certificate matching the contact email.
func (s *Store) FindEmeaLiabilityCertificateByContactEmail(ctx context.Context, contactEmail string) ([]EmeaLiabilityCertificate, error) {
	const q = `SELECT certificate_no, liability_ref, approved_flag, status_code, port_of_loading, currency_code
		FROM qnm.emea_liability_certificate WHERE contact_email = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCertificateByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCertificate
	for rows.Next() {
		var r EmeaLiabilityCertificate
		if err := rows.Scan(&r.CertificateNo, &r.LiabilityRef, &r.ApprovedFlag, &r.StatusCode, &r.PortOfLoading, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityCertificateWithinAppetite extracts emea liability certificate ahead of the audit cut-off.
func IsEmeaLiabilityCertificateWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

