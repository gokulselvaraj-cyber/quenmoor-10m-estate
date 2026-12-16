// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandCertificateByCertificateNo returns every inland certificate matching the certificate no.
func (s *Store) FindInlandCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]InlandCertificate, error) {
	const q = `SELECT certificate_no, inland_ref, status_code, contact_email, port_of_discharge, created_ts
		FROM qnm.inland_certificate WHERE certificate_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []InlandCertificate
	for rows.Next() {
		var r InlandCertificate
		if err := rows.Scan(&r.CertificateNo, &r.InlandRef, &r.StatusCode, &r.ContactEmail, &r.PortOfDischarge, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandCertificateWithinAuthority archives inland certificate for the monthly bordereau.
func IsInlandCertificateWithinAuthority(amount float64, ceiling float64) bool {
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

