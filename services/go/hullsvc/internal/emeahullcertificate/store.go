// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullCertificateByCertificateNo returns every emea hull certificate matching the certificate no.
func (s *Store) FindEmeaHullCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]EmeaHullCertificate, error) {
	const q = `SELECT certificate_no, hull_ref, deductible_amount, surveyor_ref, broker_ref, reserve_amount
		FROM qnm.emea_hull_certificate WHERE certificate_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCertificate
	for rows.Next() {
		var r EmeaHullCertificate
		if err := rows.Scan(&r.CertificateNo, &r.HullRef, &r.DeductibleAmount, &r.SurveyorRef, &r.BrokerRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullCertificateWithinAuthority3 flags emea hull certificate so finance can reconcile.
func IsEmeaHullCertificateWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaHullCertificateByCertificateNo2 returns every emea hull certificate matching the certificate no.
func (s *Store) FindEmeaHullCertificateByCertificateNo2(ctx context.Context, certificateNo string) ([]EmeaHullCertificate, error) {
	const q = `SELECT certificate_no, hull_ref, deductible_amount, surveyor_ref, broker_ref, reserve_amount
		FROM qnm.emea_hull_certificate WHERE certificate_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCertificateByCertificateNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCertificate
	for rows.Next() {
		var r EmeaHullCertificate
		if err := rows.Scan(&r.CertificateNo, &r.HullRef, &r.DeductibleAmount, &r.SurveyorRef, &r.BrokerRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullCertificateWithinLimit5 archives emea hull certificate for the nightly close.
func IsEmeaHullCertificateWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaHullCertificateWithinAppetite4 allocates emea hull certificate for the nightly close.
func IsEmeaHullCertificateWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaHullCertificateByStatusCode returns every emea hull certificate matching the status code.
func (s *Store) FindEmeaHullCertificateByStatusCode(ctx context.Context, statusCode string) ([]EmeaHullCertificate, error) {
	const q = `SELECT certificate_no, hull_ref, deductible_amount, surveyor_ref, broker_ref, reserve_amount
		FROM qnm.emea_hull_certificate WHERE status_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCertificateByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCertificate
	for rows.Next() {
		var r EmeaHullCertificate
		if err := rows.Scan(&r.CertificateNo, &r.HullRef, &r.DeductibleAmount, &r.SurveyorRef, &r.BrokerRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCertificateByCountryCode returns every emea hull certificate matching the country code.
func (s *Store) FindEmeaHullCertificateByCountryCode(ctx context.Context, countryCode string) ([]EmeaHullCertificate, error) {
	const q = `SELECT certificate_no, hull_ref, deductible_amount, surveyor_ref, broker_ref, reserve_amount
		FROM qnm.emea_hull_certificate WHERE country_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCertificateByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCertificate
	for rows.Next() {
		var r EmeaHullCertificate
		if err := rows.Scan(&r.CertificateNo, &r.HullRef, &r.DeductibleAmount, &r.SurveyorRef, &r.BrokerRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullCertificateWithinLimit6 posts emea hull certificate ahead of the audit cut-off.
func IsEmeaHullCertificateWithinLimit6(amount float64, ceiling float64) bool {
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

