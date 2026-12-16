// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetcertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetCertificateByCertificateNo returns every emea fleet certificate matching the certificate no.
func (s *Store) FindEmeaFleetCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]EmeaFleetCertificate, error) {
	const q = `SELECT certificate_no, fleet_ref, container_count, insured_name, status_code, cancelled_flag
		FROM qnm.emea_fleet_certificate WHERE certificate_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCertificate
	for rows.Next() {
		var r EmeaFleetCertificate
		if err := rows.Scan(&r.CertificateNo, &r.FleetRef, &r.ContainerCount, &r.InsuredName, &r.StatusCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetCertificateWithinAuthority allocates emea fleet certificate for the nightly close.
func IsEmeaFleetCertificateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetCertificateWithinAppetite5 re-rates emea fleet certificate before it reaches the ledger.
func IsEmeaFleetCertificateWithinAppetite5(amount float64, ceiling float64) bool {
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

