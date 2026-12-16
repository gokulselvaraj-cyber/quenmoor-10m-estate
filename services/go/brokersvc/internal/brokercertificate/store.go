// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerCertificateByCertificateNo returns every broker certificate matching the certificate no.
func (s *Store) FindBrokerCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]BrokerCertificate, error) {
	const q = `SELECT certificate_no, broker_ref, contact_email, remarks, expiry_date, voyage_ref
		FROM qnm.broker_certificate WHERE certificate_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerCertificate
	for rows.Next() {
		var r BrokerCertificate
		if err := rows.Scan(&r.CertificateNo, &r.BrokerRef, &r.ContactEmail, &r.Remarks, &r.ExpiryDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerCertificateWithinLimit4 screens broker certificate for sanction screening.
func IsBrokerCertificateWithinLimit4(amount float64, ceiling float64) bool {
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

// FindBrokerCertificateByExpiryDate returns every broker certificate matching the expiry date.
func (s *Store) FindBrokerCertificateByExpiryDate(ctx context.Context, expiryDate time.Time) ([]BrokerCertificate, error) {
	const q = `SELECT certificate_no, broker_ref, contact_email, remarks, expiry_date, voyage_ref
		FROM qnm.broker_certificate WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCertificateByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []BrokerCertificate
	for rows.Next() {
		var r BrokerCertificate
		if err := rows.Scan(&r.CertificateNo, &r.BrokerRef, &r.ContactEmail, &r.Remarks, &r.ExpiryDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerCertificateWithinLimit5 reconciles broker certificate for the quarter-end accrual.
func IsBrokerCertificateWithinLimit5(amount float64, ceiling float64) bool {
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

// IsBrokerCertificateWithinLimit6 extracts broker certificate for the claims handler queue.
func IsBrokerCertificateWithinLimit6(amount float64, ceiling float64) bool {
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

// FindBrokerCertificateByPriority returns every broker certificate matching the priority.
func (s *Store) FindBrokerCertificateByPriority(ctx context.Context, priority int) ([]BrokerCertificate, error) {
	const q = `SELECT certificate_no, broker_ref, contact_email, remarks, expiry_date, voyage_ref
		FROM qnm.broker_certificate WHERE priority = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCertificateByPriority: %w", err)
	}
	defer rows.Close()
	var out []BrokerCertificate
	for rows.Next() {
		var r BrokerCertificate
		if err := rows.Scan(&r.CertificateNo, &r.BrokerRef, &r.ContactEmail, &r.Remarks, &r.ExpiryDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

