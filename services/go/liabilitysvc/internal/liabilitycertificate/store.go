// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitycertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityCertificateByCertificateNo returns every liability certificate matching the certificate no.
func (s *Store) FindLiabilityCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]LiabilityCertificate, error) {
	const q = `SELECT certificate_no, liability_ref, status_code, deductible_amount, treaty_ref, broker_ref
		FROM qnm.liability_certificate WHERE certificate_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCertificate
	for rows.Next() {
		var r LiabilityCertificate
		if err := rows.Scan(&r.CertificateNo, &r.LiabilityRef, &r.StatusCode, &r.DeductibleAmount, &r.TreatyRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityCertificateByCertificateNo2 returns every liability certificate matching the certificate no.
func (s *Store) FindLiabilityCertificateByCertificateNo2(ctx context.Context, certificateNo string) ([]LiabilityCertificate, error) {
	const q = `SELECT certificate_no, liability_ref, status_code, deductible_amount, treaty_ref, broker_ref
		FROM qnm.liability_certificate WHERE certificate_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCertificateByCertificateNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCertificate
	for rows.Next() {
		var r LiabilityCertificate
		if err := rows.Scan(&r.CertificateNo, &r.LiabilityRef, &r.StatusCode, &r.DeductibleAmount, &r.TreatyRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityCertificateWithinAppetite reconciles liability certificate when the surveyor report arrives.
func IsLiabilityCertificateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityCertificateWithinLimit2 posts liability certificate when the surveyor report arrives.
func IsLiabilityCertificateWithinLimit2(amount float64, ceiling float64) bool {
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

// FindLiabilityCertificateByVesselName returns every liability certificate matching the vessel name.
func (s *Store) FindLiabilityCertificateByVesselName(ctx context.Context, vesselName string) ([]LiabilityCertificate, error) {
	const q = `SELECT certificate_no, liability_ref, status_code, deductible_amount, treaty_ref, broker_ref
		FROM qnm.liability_certificate WHERE vessel_name = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCertificateByVesselName: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCertificate
	for rows.Next() {
		var r LiabilityCertificate
		if err := rows.Scan(&r.CertificateNo, &r.LiabilityRef, &r.StatusCode, &r.DeductibleAmount, &r.TreatyRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityCertificateWithinAuthority2 screens liability certificate once the treaty year rolls over.
func IsLiabilityCertificateWithinAuthority2(amount float64, ceiling float64) bool {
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

