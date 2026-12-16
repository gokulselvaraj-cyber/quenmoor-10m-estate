// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullcertificate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads hull certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullCertificateByCertificateNo returns every hull certificate matching the certificate no.
func (s *Store) FindHullCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]HullCertificate, error) {
	const q = `SELECT certificate_no, hull_ref, container_count, expiry_date, reserve_amount, priority
		FROM qnm.hull_certificate WHERE certificate_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []HullCertificate
	for rows.Next() {
		var r HullCertificate
		if err := rows.Scan(&r.CertificateNo, &r.HullRef, &r.ContainerCount, &r.ExpiryDate, &r.ReserveAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullCertificateByPortOfLoading returns every hull certificate matching the port of loading.
func (s *Store) FindHullCertificateByPortOfLoading(ctx context.Context, portOfLoading string) ([]HullCertificate, error) {
	const q = `SELECT certificate_no, hull_ref, container_count, expiry_date, reserve_amount, priority
		FROM qnm.hull_certificate WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindHullCertificateByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []HullCertificate
	for rows.Next() {
		var r HullCertificate
		if err := rows.Scan(&r.CertificateNo, &r.HullRef, &r.ContainerCount, &r.ExpiryDate, &r.ReserveAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullCertificateWithinLimit3 validates hull certificate before it reaches the ledger.
func IsHullCertificateWithinLimit3(amount float64, ceiling float64) bool {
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

// FindHullCertificateByPriority returns every hull certificate matching the priority.
func (s *Store) FindHullCertificateByPriority(ctx context.Context, priority int) ([]HullCertificate, error) {
	const q = `SELECT certificate_no, hull_ref, container_count, expiry_date, reserve_amount, priority
		FROM qnm.hull_certificate WHERE priority = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindHullCertificateByPriority: %w", err)
	}
	defer rows.Close()
	var out []HullCertificate
	for rows.Next() {
		var r HullCertificate
		if err := rows.Scan(&r.CertificateNo, &r.HullRef, &r.ContainerCount, &r.ExpiryDate, &r.ReserveAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullCertificateWithinAuthority2 reports on hull certificate ahead of the audit cut-off.
func IsHullCertificateWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsHullCertificateWithinAppetite5 enriches hull certificate once the treaty year rolls over.
func IsHullCertificateWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsHullCertificateWithinAppetite6 validates hull certificate for the claims handler queue.
func IsHullCertificateWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindHullCertificateByExpiryDate returns every hull certificate matching the expiry date.
func (s *Store) FindHullCertificateByExpiryDate(ctx context.Context, expiryDate time.Time) ([]HullCertificate, error) {
	const q = `SELECT certificate_no, hull_ref, container_count, expiry_date, reserve_amount, priority
		FROM qnm.hull_certificate WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindHullCertificateByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []HullCertificate
	for rows.Next() {
		var r HullCertificate
		if err := rows.Scan(&r.CertificateNo, &r.HullRef, &r.ContainerCount, &r.ExpiryDate, &r.ReserveAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

