// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandcertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac inland certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacInlandCertificateByCertificateNo returns every apac inland certificate matching the certificate no.
func (s *Store) FindApacInlandCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]ApacInlandCertificate, error) {
	const q = `SELECT certificate_no, inland_ref, effective_date, line_count, gross_amount, cancelled_flag
		FROM qnm.apac_inland_certificate WHERE certificate_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandCertificate
	for rows.Next() {
		var r ApacInlandCertificate
		if err := rows.Scan(&r.CertificateNo, &r.InlandRef, &r.EffectiveDate, &r.LineCount, &r.GrossAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandCertificateByInlandRef returns every apac inland certificate matching the inland ref.
func (s *Store) FindApacInlandCertificateByInlandRef(ctx context.Context, inlandRef string) ([]ApacInlandCertificate, error) {
	const q = `SELECT certificate_no, inland_ref, effective_date, line_count, gross_amount, cancelled_flag
		FROM qnm.apac_inland_certificate WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandCertificateByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandCertificate
	for rows.Next() {
		var r ApacInlandCertificate
		if err := rows.Scan(&r.CertificateNo, &r.InlandRef, &r.EffectiveDate, &r.LineCount, &r.GrossAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandCertificateWithinAppetite3 archives apac inland certificate for the nightly close.
func IsApacInlandCertificateWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindApacInlandCertificateByPortOfDischarge returns every apac inland certificate matching the port of discharge.
func (s *Store) FindApacInlandCertificateByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ApacInlandCertificate, error) {
	const q = `SELECT certificate_no, inland_ref, effective_date, line_count, gross_amount, cancelled_flag
		FROM qnm.apac_inland_certificate WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandCertificateByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandCertificate
	for rows.Next() {
		var r ApacInlandCertificate
		if err := rows.Scan(&r.CertificateNo, &r.InlandRef, &r.EffectiveDate, &r.LineCount, &r.GrossAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

