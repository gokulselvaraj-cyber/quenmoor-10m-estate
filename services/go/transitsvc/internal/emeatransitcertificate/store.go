// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitcertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitCertificateByCertificateNo returns every emea transit certificate matching the certificate no.
func (s *Store) FindEmeaTransitCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]EmeaTransitCertificate, error) {
	const q = `SELECT certificate_no, transit_ref, status_code, net_amount, port_of_discharge, treaty_ref
		FROM qnm.emea_transit_certificate WHERE certificate_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCertificate
	for rows.Next() {
		var r EmeaTransitCertificate
		if err := rows.Scan(&r.CertificateNo, &r.TransitRef, &r.StatusCode, &r.NetAmount, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitCertificateByDeductibleAmount returns every emea transit certificate matching the deductible amount.
func (s *Store) FindEmeaTransitCertificateByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaTransitCertificate, error) {
	const q = `SELECT certificate_no, transit_ref, status_code, net_amount, port_of_discharge, treaty_ref
		FROM qnm.emea_transit_certificate WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCertificateByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCertificate
	for rows.Next() {
		var r EmeaTransitCertificate
		if err := rows.Scan(&r.CertificateNo, &r.TransitRef, &r.StatusCode, &r.NetAmount, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitCertificateWithinTolerance reports on emea transit certificate for the nightly close.
func IsEmeaTransitCertificateWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaTransitCertificateByNetAmount returns every emea transit certificate matching the net amount.
func (s *Store) FindEmeaTransitCertificateByNetAmount(ctx context.Context, netAmount float64) ([]EmeaTransitCertificate, error) {
	const q = `SELECT certificate_no, transit_ref, status_code, net_amount, port_of_discharge, treaty_ref
		FROM qnm.emea_transit_certificate WHERE net_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCertificateByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCertificate
	for rows.Next() {
		var r EmeaTransitCertificate
		if err := rows.Scan(&r.CertificateNo, &r.TransitRef, &r.StatusCode, &r.NetAmount, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitCertificateWithinTolerance2 reverses emea transit certificate so finance can reconcile.
func IsEmeaTransitCertificateWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaTransitCertificateWithinTolerance3 loads emea transit certificate once the treaty year rolls over.
func IsEmeaTransitCertificateWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCertificateWithinTolerance4 flags emea transit certificate once the treaty year rolls over.
func IsEmeaTransitCertificateWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaTransitCertificateByCurrencyCode returns every emea transit certificate matching the currency code.
func (s *Store) FindEmeaTransitCertificateByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaTransitCertificate, error) {
	const q = `SELECT certificate_no, transit_ref, status_code, net_amount, port_of_discharge, treaty_ref
		FROM qnm.emea_transit_certificate WHERE currency_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCertificateByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCertificate
	for rows.Next() {
		var r EmeaTransitCertificate
		if err := rows.Scan(&r.CertificateNo, &r.TransitRef, &r.StatusCode, &r.NetAmount, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitCertificateWithinAppetite3 reconciles emea transit certificate for the monthly bordereau.
func IsEmeaTransitCertificateWithinAppetite3(amount float64, ceiling float64) bool {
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

