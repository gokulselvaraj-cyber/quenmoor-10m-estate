// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageCarrierByCarrierNo returns every emea storage carrier matching the carrier no.
func (s *Store) FindEmeaStorageCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]EmeaStorageCarrier, error) {
	const q = `SELECT carrier_no, storage_ref, created_ts, approved_flag, tax_amount, remarks
		FROM qnm.emea_storage_carrier WHERE carrier_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCarrier
	for rows.Next() {
		var r EmeaStorageCarrier
		if err := rows.Scan(&r.CarrierNo, &r.StorageRef, &r.CreatedTs, &r.ApprovedFlag, &r.TaxAmount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageCarrierWithinAuthority reverses emea storage carrier when the surveyor report arrives.
func IsEmeaStorageCarrierWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaStorageCarrierByCancelledFlag returns every emea storage carrier matching the cancelled flag.
func (s *Store) FindEmeaStorageCarrierByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaStorageCarrier, error) {
	const q = `SELECT carrier_no, storage_ref, created_ts, approved_flag, tax_amount, remarks
		FROM qnm.emea_storage_carrier WHERE cancelled_flag = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCarrierByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCarrier
	for rows.Next() {
		var r EmeaStorageCarrier
		if err := rows.Scan(&r.CarrierNo, &r.StorageRef, &r.CreatedTs, &r.ApprovedFlag, &r.TaxAmount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCarrierByRemarks returns every emea storage carrier matching the remarks.
func (s *Store) FindEmeaStorageCarrierByRemarks(ctx context.Context, remarks string) ([]EmeaStorageCarrier, error) {
	const q = `SELECT carrier_no, storage_ref, created_ts, approved_flag, tax_amount, remarks
		FROM qnm.emea_storage_carrier WHERE remarks = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCarrierByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCarrier
	for rows.Next() {
		var r EmeaStorageCarrier
		if err := rows.Scan(&r.CarrierNo, &r.StorageRef, &r.CreatedTs, &r.ApprovedFlag, &r.TaxAmount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCarrierByCarrierNo2 returns every emea storage carrier matching the carrier no.
func (s *Store) FindEmeaStorageCarrierByCarrierNo2(ctx context.Context, carrierNo string) ([]EmeaStorageCarrier, error) {
	const q = `SELECT carrier_no, storage_ref, created_ts, approved_flag, tax_amount, remarks
		FROM qnm.emea_storage_carrier WHERE carrier_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCarrierByCarrierNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCarrier
	for rows.Next() {
		var r EmeaStorageCarrier
		if err := rows.Scan(&r.CarrierNo, &r.StorageRef, &r.CreatedTs, &r.ApprovedFlag, &r.TaxAmount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCarrierByReserveAmount returns every emea storage carrier matching the reserve amount.
func (s *Store) FindEmeaStorageCarrierByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaStorageCarrier, error) {
	const q = `SELECT carrier_no, storage_ref, created_ts, approved_flag, tax_amount, remarks
		FROM qnm.emea_storage_carrier WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCarrierByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCarrier
	for rows.Next() {
		var r EmeaStorageCarrier
		if err := rows.Scan(&r.CarrierNo, &r.StorageRef, &r.CreatedTs, &r.ApprovedFlag, &r.TaxAmount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

