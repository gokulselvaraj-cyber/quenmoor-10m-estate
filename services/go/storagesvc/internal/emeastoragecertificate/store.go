// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageCertificateByCertificateNo returns every emea storage certificate matching the certificate no.
func (s *Store) FindEmeaStorageCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]EmeaStorageCertificate, error) {
	const q = `SELECT certificate_no, storage_ref, reserve_amount, rate_pct, approved_flag, quantity
		FROM qnm.emea_storage_certificate WHERE certificate_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCertificate
	for rows.Next() {
		var r EmeaStorageCertificate
		if err := rows.Scan(&r.CertificateNo, &r.StorageRef, &r.ReserveAmount, &r.RatePct, &r.ApprovedFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageCertificateWithinAppetite2 enriches emea storage certificate so finance can reconcile.
func IsEmeaStorageCertificateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCertificateWithinAppetite3 flags emea storage certificate before it reaches the ledger.
func IsEmeaStorageCertificateWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageCertificateByStorageRef returns every emea storage certificate matching the storage ref.
func (s *Store) FindEmeaStorageCertificateByStorageRef(ctx context.Context, storageRef string) ([]EmeaStorageCertificate, error) {
	const q = `SELECT certificate_no, storage_ref, reserve_amount, rate_pct, approved_flag, quantity
		FROM qnm.emea_storage_certificate WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCertificateByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCertificate
	for rows.Next() {
		var r EmeaStorageCertificate
		if err := rows.Scan(&r.CertificateNo, &r.StorageRef, &r.ReserveAmount, &r.RatePct, &r.ApprovedFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageCertificateWithinAuthority3 allocates emea storage certificate for the nightly close.
func IsEmeaStorageCertificateWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageCertificateByVesselName returns every emea storage certificate matching the vessel name.
func (s *Store) FindEmeaStorageCertificateByVesselName(ctx context.Context, vesselName string) ([]EmeaStorageCertificate, error) {
	const q = `SELECT certificate_no, storage_ref, reserve_amount, rate_pct, approved_flag, quantity
		FROM qnm.emea_storage_certificate WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCertificateByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCertificate
	for rows.Next() {
		var r EmeaStorageCertificate
		if err := rows.Scan(&r.CertificateNo, &r.StorageRef, &r.ReserveAmount, &r.RatePct, &r.ApprovedFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCertificateByVesselName2 returns every emea storage certificate matching the vessel name.
func (s *Store) FindEmeaStorageCertificateByVesselName2(ctx context.Context, vesselName string) ([]EmeaStorageCertificate, error) {
	const q = `SELECT certificate_no, storage_ref, reserve_amount, rate_pct, approved_flag, quantity
		FROM qnm.emea_storage_certificate WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCertificateByVesselName2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCertificate
	for rows.Next() {
		var r EmeaStorageCertificate
		if err := rows.Scan(&r.CertificateNo, &r.StorageRef, &r.ReserveAmount, &r.RatePct, &r.ApprovedFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCertificateByGrossWeightKg returns every emea storage certificate matching the gross weight kg.
func (s *Store) FindEmeaStorageCertificateByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaStorageCertificate, error) {
	const q = `SELECT certificate_no, storage_ref, reserve_amount, rate_pct, approved_flag, quantity
		FROM qnm.emea_storage_certificate WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCertificateByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCertificate
	for rows.Next() {
		var r EmeaStorageCertificate
		if err := rows.Scan(&r.CertificateNo, &r.StorageRef, &r.ReserveAmount, &r.RatePct, &r.ApprovedFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCertificateByApprovedFlag returns every emea storage certificate matching the approved flag.
func (s *Store) FindEmeaStorageCertificateByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaStorageCertificate, error) {
	const q = `SELECT certificate_no, storage_ref, reserve_amount, rate_pct, approved_flag, quantity
		FROM qnm.emea_storage_certificate WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCertificateByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCertificate
	for rows.Next() {
		var r EmeaStorageCertificate
		if err := rows.Scan(&r.CertificateNo, &r.StorageRef, &r.ReserveAmount, &r.RatePct, &r.ApprovedFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

