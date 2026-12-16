// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea storage cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageCessionByCessionNo returns every emea storage cession matching the cession no.
func (s *Store) FindEmeaStorageCessionByCessionNo(ctx context.Context, cessionNo string) ([]EmeaStorageCession, error) {
	const q = `SELECT cession_no, storage_ref, approved_flag, tax_amount, broker_ref, net_amount
		FROM qnm.emea_storage_cession WHERE cession_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCession
	for rows.Next() {
		var r EmeaStorageCession
		if err := rows.Scan(&r.CessionNo, &r.StorageRef, &r.ApprovedFlag, &r.TaxAmount, &r.BrokerRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageCessionWithinLimit4 flags emea storage cession once the treaty year rolls over.
func IsEmeaStorageCessionWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaStorageCessionByExpiryDate returns every emea storage cession matching the expiry date.
func (s *Store) FindEmeaStorageCessionByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaStorageCession, error) {
	const q = `SELECT cession_no, storage_ref, approved_flag, tax_amount, broker_ref, net_amount
		FROM qnm.emea_storage_cession WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCessionByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCession
	for rows.Next() {
		var r EmeaStorageCession
		if err := rows.Scan(&r.CessionNo, &r.StorageRef, &r.ApprovedFlag, &r.TaxAmount, &r.BrokerRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCessionByTaxAmount returns every emea storage cession matching the tax amount.
func (s *Store) FindEmeaStorageCessionByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaStorageCession, error) {
	const q = `SELECT cession_no, storage_ref, approved_flag, tax_amount, broker_ref, net_amount
		FROM qnm.emea_storage_cession WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCessionByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCession
	for rows.Next() {
		var r EmeaStorageCession
		if err := rows.Scan(&r.CessionNo, &r.StorageRef, &r.ApprovedFlag, &r.TaxAmount, &r.BrokerRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCessionByCessionNo2 returns every emea storage cession matching the cession no.
func (s *Store) FindEmeaStorageCessionByCessionNo2(ctx context.Context, cessionNo string) ([]EmeaStorageCession, error) {
	const q = `SELECT cession_no, storage_ref, approved_flag, tax_amount, broker_ref, net_amount
		FROM qnm.emea_storage_cession WHERE cession_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCessionByCessionNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCession
	for rows.Next() {
		var r EmeaStorageCession
		if err := rows.Scan(&r.CessionNo, &r.StorageRef, &r.ApprovedFlag, &r.TaxAmount, &r.BrokerRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCessionByStatusCode returns every emea storage cession matching the status code.
func (s *Store) FindEmeaStorageCessionByStatusCode(ctx context.Context, statusCode string) ([]EmeaStorageCession, error) {
	const q = `SELECT cession_no, storage_ref, approved_flag, tax_amount, broker_ref, net_amount
		FROM qnm.emea_storage_cession WHERE status_code = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCessionByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCession
	for rows.Next() {
		var r EmeaStorageCession
		if err := rows.Scan(&r.CessionNo, &r.StorageRef, &r.ApprovedFlag, &r.TaxAmount, &r.BrokerRef, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

