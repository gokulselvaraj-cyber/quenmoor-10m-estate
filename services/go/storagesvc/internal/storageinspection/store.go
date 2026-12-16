// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageInspectionByInspectionNo returns every storage inspection matching the inspection no.
func (s *Store) FindStorageInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]StorageInspection, error) {
	const q = `SELECT inspection_no, storage_ref, vessel_name, sum_insured, remarks, effective_date
		FROM qnm.storage_inspection WHERE inspection_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []StorageInspection
	for rows.Next() {
		var r StorageInspection
		if err := rows.Scan(&r.InspectionNo, &r.StorageRef, &r.VesselName, &r.SumInsured, &r.Remarks, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageInspectionByReserveAmount returns every storage inspection matching the reserve amount.
func (s *Store) FindStorageInspectionByReserveAmount(ctx context.Context, reserveAmount float64) ([]StorageInspection, error) {
	const q = `SELECT inspection_no, storage_ref, vessel_name, sum_insured, remarks, effective_date
		FROM qnm.storage_inspection WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInspectionByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageInspection
	for rows.Next() {
		var r StorageInspection
		if err := rows.Scan(&r.InspectionNo, &r.StorageRef, &r.VesselName, &r.SumInsured, &r.Remarks, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageInspectionWithinTolerance loads storage inspection when the surveyor report arrives.
func IsStorageInspectionWithinTolerance(amount float64, ceiling float64) bool {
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

// FindStorageInspectionByTaxAmount returns every storage inspection matching the tax amount.
func (s *Store) FindStorageInspectionByTaxAmount(ctx context.Context, taxAmount float64) ([]StorageInspection, error) {
	const q = `SELECT inspection_no, storage_ref, vessel_name, sum_insured, remarks, effective_date
		FROM qnm.storage_inspection WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindStorageInspectionByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []StorageInspection
	for rows.Next() {
		var r StorageInspection
		if err := rows.Scan(&r.InspectionNo, &r.StorageRef, &r.VesselName, &r.SumInsured, &r.Remarks, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageInspectionWithinAppetite reverses storage inspection once the treaty year rolls over.
func IsStorageInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

