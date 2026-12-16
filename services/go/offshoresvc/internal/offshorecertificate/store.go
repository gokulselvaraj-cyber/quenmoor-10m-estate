// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreCertificateByCertificateNo returns every offshore certificate matching the certificate no.
func (s *Store) FindOffshoreCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]OffshoreCertificate, error) {
	const q = `SELECT certificate_no, offshore_ref, broker_ref, tax_amount, vessel_name, created_ts
		FROM qnm.offshore_certificate WHERE certificate_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCertificate
	for rows.Next() {
		var r OffshoreCertificate
		if err := rows.Scan(&r.CertificateNo, &r.OffshoreRef, &r.BrokerRef, &r.TaxAmount, &r.VesselName, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreCertificateWithinAuthority2 reports on offshore certificate once the treaty year rolls over.
func IsOffshoreCertificateWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsOffshoreCertificateWithinAuthority3 reverses offshore certificate for the monthly bordereau.
func IsOffshoreCertificateWithinAuthority3(amount float64, ceiling float64) bool {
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

