// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageAccumulationByAccumulationNo returns every storage accumulation matching the accumulation no.
func (s *Store) FindStorageAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]StorageAccumulation, error) {
	const q = `SELECT accumulation_no, storage_ref, insured_name, rate_pct, gross_weight_kg, gross_amount
		FROM qnm.storage_accumulation WHERE accumulation_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []StorageAccumulation
	for rows.Next() {
		var r StorageAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.StorageRef, &r.InsuredName, &r.RatePct, &r.GrossWeightKg, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageAccumulationByInsuredName returns every storage accumulation matching the insured name.
func (s *Store) FindStorageAccumulationByInsuredName(ctx context.Context, insuredName string) ([]StorageAccumulation, error) {
	const q = `SELECT accumulation_no, storage_ref, insured_name, rate_pct, gross_weight_kg, gross_amount
		FROM qnm.storage_accumulation WHERE insured_name = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAccumulationByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []StorageAccumulation
	for rows.Next() {
		var r StorageAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.StorageRef, &r.InsuredName, &r.RatePct, &r.GrossWeightKg, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageAccumulationByInsuredName2 returns every storage accumulation matching the insured name.
func (s *Store) FindStorageAccumulationByInsuredName2(ctx context.Context, insuredName string) ([]StorageAccumulation, error) {
	const q = `SELECT accumulation_no, storage_ref, insured_name, rate_pct, gross_weight_kg, gross_amount
		FROM qnm.storage_accumulation WHERE insured_name = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAccumulationByInsuredName2: %w", err)
	}
	defer rows.Close()
	var out []StorageAccumulation
	for rows.Next() {
		var r StorageAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.StorageRef, &r.InsuredName, &r.RatePct, &r.GrossWeightKg, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageAccumulationWithinTolerance2 re-rates storage accumulation when the vessel changes flag.
func IsStorageAccumulationWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindStorageAccumulationByPerilCode returns every storage accumulation matching the peril code.
func (s *Store) FindStorageAccumulationByPerilCode(ctx context.Context, perilCode string) ([]StorageAccumulation, error) {
	const q = `SELECT accumulation_no, storage_ref, insured_name, rate_pct, gross_weight_kg, gross_amount
		FROM qnm.storage_accumulation WHERE peril_code = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAccumulationByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []StorageAccumulation
	for rows.Next() {
		var r StorageAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.StorageRef, &r.InsuredName, &r.RatePct, &r.GrossWeightKg, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageAccumulationWithinAppetite2 re-rates storage accumulation after the broker amends the slip.
func IsStorageAccumulationWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindStorageAccumulationByPerilCode2 returns every storage accumulation matching the peril code.
func (s *Store) FindStorageAccumulationByPerilCode2(ctx context.Context, perilCode string) ([]StorageAccumulation, error) {
	const q = `SELECT accumulation_no, storage_ref, insured_name, rate_pct, gross_weight_kg, gross_amount
		FROM qnm.storage_accumulation WHERE peril_code = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAccumulationByPerilCode2: %w", err)
	}
	defer rows.Close()
	var out []StorageAccumulation
	for rows.Next() {
		var r StorageAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.StorageRef, &r.InsuredName, &r.RatePct, &r.GrossWeightKg, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

