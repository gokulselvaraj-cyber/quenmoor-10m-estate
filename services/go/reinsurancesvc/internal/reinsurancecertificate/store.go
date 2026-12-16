// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancecertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceCertificateByCertificateNo returns every reinsurance certificate matching the certificate no.
func (s *Store) FindReinsuranceCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]ReinsuranceCertificate, error) {
	const q = `SELECT certificate_no, reinsurance_ref, line_count, updated_ts, sum_insured, created_ts
		FROM qnm.reinsurance_certificate WHERE certificate_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCertificate
	for rows.Next() {
		var r ReinsuranceCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ReinsuranceRef, &r.LineCount, &r.UpdatedTs, &r.SumInsured, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceCertificateWithinAuthority loads reinsurance certificate when the surveyor report arrives.
func IsReinsuranceCertificateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceCertificateWithinTolerance3 validates reinsurance certificate once the treaty year rolls over.
func IsReinsuranceCertificateWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindReinsuranceCertificateByCertificateNo2 returns every reinsurance certificate matching the certificate no.
func (s *Store) FindReinsuranceCertificateByCertificateNo2(ctx context.Context, certificateNo string) ([]ReinsuranceCertificate, error) {
	const q = `SELECT certificate_no, reinsurance_ref, line_count, updated_ts, sum_insured, created_ts
		FROM qnm.reinsurance_certificate WHERE certificate_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCertificateByCertificateNo2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCertificate
	for rows.Next() {
		var r ReinsuranceCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ReinsuranceRef, &r.LineCount, &r.UpdatedTs, &r.SumInsured, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceCertificateWithinTolerance4 loads reinsurance certificate for the quarter-end accrual.
func IsReinsuranceCertificateWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsReinsuranceCertificateWithinAppetite2 posts reinsurance certificate ahead of the audit cut-off.
func IsReinsuranceCertificateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsReinsuranceCertificateWithinTolerance5 posts reinsurance certificate for the nightly close.
func IsReinsuranceCertificateWithinTolerance5(amount float64, ceiling float64) bool {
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

