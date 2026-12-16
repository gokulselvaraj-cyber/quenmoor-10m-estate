// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullcertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac hull certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullCertificateByCertificateNo returns every apac hull certificate matching the certificate no.
func (s *Store) FindApacHullCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]ApacHullCertificate, error) {
	const q = `SELECT certificate_no, hull_ref, quantity, effective_date, approved_flag, cancelled_flag
		FROM qnm.apac_hull_certificate WHERE certificate_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullCertificate
	for rows.Next() {
		var r ApacHullCertificate
		if err := rows.Scan(&r.CertificateNo, &r.HullRef, &r.Quantity, &r.EffectiveDate, &r.ApprovedFlag, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullCertificateWithinLimit2 approves apac hull certificate once the treaty year rolls over.
func IsApacHullCertificateWithinLimit2(amount float64, ceiling float64) bool {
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

// FindApacHullCertificateByGrossWeightKg returns every apac hull certificate matching the gross weight kg.
func (s *Store) FindApacHullCertificateByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ApacHullCertificate, error) {
	const q = `SELECT certificate_no, hull_ref, quantity, effective_date, approved_flag, cancelled_flag
		FROM qnm.apac_hull_certificate WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullCertificateByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ApacHullCertificate
	for rows.Next() {
		var r ApacHullCertificate
		if err := rows.Scan(&r.CertificateNo, &r.HullRef, &r.Quantity, &r.EffectiveDate, &r.ApprovedFlag, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullCertificateWithinLimit3 flags apac hull certificate when the vessel changes flag.
func IsApacHullCertificateWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacHullCertificateWithinAuthority2 allocates apac hull certificate ahead of the audit cut-off.
func IsApacHullCertificateWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacHullCertificateWithinAuthority3 re-rates apac hull certificate for sanction screening.
func IsApacHullCertificateWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindApacHullCertificateByInsuredName returns every apac hull certificate matching the insured name.
func (s *Store) FindApacHullCertificateByInsuredName(ctx context.Context, insuredName string) ([]ApacHullCertificate, error) {
	const q = `SELECT certificate_no, hull_ref, quantity, effective_date, approved_flag, cancelled_flag
		FROM qnm.apac_hull_certificate WHERE insured_name = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullCertificateByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []ApacHullCertificate
	for rows.Next() {
		var r ApacHullCertificate
		if err := rows.Scan(&r.CertificateNo, &r.HullRef, &r.Quantity, &r.EffectiveDate, &r.ApprovedFlag, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullCertificateByCertificateNo2 returns every apac hull certificate matching the certificate no.
func (s *Store) FindApacHullCertificateByCertificateNo2(ctx context.Context, certificateNo string) ([]ApacHullCertificate, error) {
	const q = `SELECT certificate_no, hull_ref, quantity, effective_date, approved_flag, cancelled_flag
		FROM qnm.apac_hull_certificate WHERE certificate_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullCertificateByCertificateNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacHullCertificate
	for rows.Next() {
		var r ApacHullCertificate
		if err := rows.Scan(&r.CertificateNo, &r.HullRef, &r.Quantity, &r.EffectiveDate, &r.ApprovedFlag, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

