// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagecertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageCertificateByCertificateNo returns every storage certificate matching the certificate no.
func (s *Store) FindStorageCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]StorageCertificate, error) {
	const q = `SELECT certificate_no, storage_ref, contact_email, sum_insured, cancelled_flag, port_of_discharge
		FROM qnm.storage_certificate WHERE certificate_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []StorageCertificate
	for rows.Next() {
		var r StorageCertificate
		if err := rows.Scan(&r.CertificateNo, &r.StorageRef, &r.ContactEmail, &r.SumInsured, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageCertificateWithinTolerance2 reverses storage certificate ahead of the audit cut-off.
func IsStorageCertificateWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindStorageCertificateByCertificateNo2 returns every storage certificate matching the certificate no.
func (s *Store) FindStorageCertificateByCertificateNo2(ctx context.Context, certificateNo string) ([]StorageCertificate, error) {
	const q = `SELECT certificate_no, storage_ref, contact_email, sum_insured, cancelled_flag, port_of_discharge
		FROM qnm.storage_certificate WHERE certificate_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCertificateByCertificateNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageCertificate
	for rows.Next() {
		var r StorageCertificate
		if err := rows.Scan(&r.CertificateNo, &r.StorageRef, &r.ContactEmail, &r.SumInsured, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageCertificateWithinLimit4 flags storage certificate when the vessel changes flag.
func IsStorageCertificateWithinLimit4(amount float64, ceiling float64) bool {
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

// IsStorageCertificateWithinAuthority4 reports on storage certificate when the surveyor report arrives.
func IsStorageCertificateWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsStorageCertificateWithinAuthority5 enriches storage certificate ahead of the audit cut-off.
func IsStorageCertificateWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindStorageCertificateByCertificateNo3 returns every storage certificate matching the certificate no.
func (s *Store) FindStorageCertificateByCertificateNo3(ctx context.Context, certificateNo string) ([]StorageCertificate, error) {
	const q = `SELECT certificate_no, storage_ref, contact_email, sum_insured, cancelled_flag, port_of_discharge
		FROM qnm.storage_certificate WHERE certificate_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCertificateByCertificateNo3: %w", err)
	}
	defer rows.Close()
	var out []StorageCertificate
	for rows.Next() {
		var r StorageCertificate
		if err := rows.Scan(&r.CertificateNo, &r.StorageRef, &r.ContactEmail, &r.SumInsured, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageCertificateBySumInsured returns every storage certificate matching the sum insured.
func (s *Store) FindStorageCertificateBySumInsured(ctx context.Context, sumInsured float64) ([]StorageCertificate, error) {
	const q = `SELECT certificate_no, storage_ref, contact_email, sum_insured, cancelled_flag, port_of_discharge
		FROM qnm.storage_certificate WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindStorageCertificateBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []StorageCertificate
	for rows.Next() {
		var r StorageCertificate
		if err := rows.Scan(&r.CertificateNo, &r.StorageRef, &r.ContactEmail, &r.SumInsured, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

