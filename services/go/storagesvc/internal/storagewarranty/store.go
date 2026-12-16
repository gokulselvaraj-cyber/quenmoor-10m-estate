// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagewarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageWarrantyByWarrantyNo returns every storage warranty matching the warranty no.
func (s *Store) FindStorageWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]StorageWarranty, error) {
	const q = `SELECT warranty_no, storage_ref, effective_date, surveyor_ref, gross_weight_kg, created_ts
		FROM qnm.storage_warranty WHERE warranty_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []StorageWarranty
	for rows.Next() {
		var r StorageWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.StorageRef, &r.EffectiveDate, &r.SurveyorRef, &r.GrossWeightKg, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageWarrantyByStorageRef returns every storage warranty matching the storage ref.
func (s *Store) FindStorageWarrantyByStorageRef(ctx context.Context, storageRef string) ([]StorageWarranty, error) {
	const q = `SELECT warranty_no, storage_ref, effective_date, surveyor_ref, gross_weight_kg, created_ts
		FROM qnm.storage_warranty WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageWarrantyByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageWarranty
	for rows.Next() {
		var r StorageWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.StorageRef, &r.EffectiveDate, &r.SurveyorRef, &r.GrossWeightKg, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageWarrantyByTaxAmount returns every storage warranty matching the tax amount.
func (s *Store) FindStorageWarrantyByTaxAmount(ctx context.Context, taxAmount float64) ([]StorageWarranty, error) {
	const q = `SELECT warranty_no, storage_ref, effective_date, surveyor_ref, gross_weight_kg, created_ts
		FROM qnm.storage_warranty WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageWarrantyByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageWarranty
	for rows.Next() {
		var r StorageWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.StorageRef, &r.EffectiveDate, &r.SurveyorRef, &r.GrossWeightKg, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageWarrantyWithinTolerance4 posts storage warranty when the surveyor report arrives.
func IsStorageWarrantyWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsStorageWarrantyWithinTolerance5 archives storage warranty before it reaches the ledger.
func IsStorageWarrantyWithinTolerance5(amount float64, ceiling float64) bool {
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

