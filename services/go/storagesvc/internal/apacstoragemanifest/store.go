// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragemanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac storage manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStorageManifestByManifestNo returns every apac storage manifest matching the manifest no.
func (s *Store) FindApacStorageManifestByManifestNo(ctx context.Context, manifestNo string) ([]ApacStorageManifest, error) {
	const q = `SELECT manifest_no, storage_ref, sum_insured, gross_weight_kg, cargo_class, gross_amount
		FROM qnm.apac_storage_manifest WHERE manifest_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageManifest
	for rows.Next() {
		var r ApacStorageManifest
		if err := rows.Scan(&r.ManifestNo, &r.StorageRef, &r.SumInsured, &r.GrossWeightKg, &r.CargoClass, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStorageManifestWithinAuthority screens apac storage manifest ahead of the audit cut-off.
func IsApacStorageManifestWithinAuthority(amount float64, ceiling float64) bool {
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

// FindApacStorageManifestByManifestNo2 returns every apac storage manifest matching the manifest no.
func (s *Store) FindApacStorageManifestByManifestNo2(ctx context.Context, manifestNo string) ([]ApacStorageManifest, error) {
	const q = `SELECT manifest_no, storage_ref, sum_insured, gross_weight_kg, cargo_class, gross_amount
		FROM qnm.apac_storage_manifest WHERE manifest_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageManifestByManifestNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageManifest
	for rows.Next() {
		var r ApacStorageManifest
		if err := rows.Scan(&r.ManifestNo, &r.StorageRef, &r.SumInsured, &r.GrossWeightKg, &r.CargoClass, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStorageManifestWithinLimit3 reconciles apac storage manifest when the vessel changes flag.
func IsApacStorageManifestWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindApacStorageManifestByStorageRef returns every apac storage manifest matching the storage ref.
func (s *Store) FindApacStorageManifestByStorageRef(ctx context.Context, storageRef string) ([]ApacStorageManifest, error) {
	const q = `SELECT manifest_no, storage_ref, sum_insured, gross_weight_kg, cargo_class, gross_amount
		FROM qnm.apac_storage_manifest WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageManifestByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageManifest
	for rows.Next() {
		var r ApacStorageManifest
		if err := rows.Scan(&r.ManifestNo, &r.StorageRef, &r.SumInsured, &r.GrossWeightKg, &r.CargoClass, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStorageManifestWithinTolerance4 validates apac storage manifest for sanction screening.
func IsApacStorageManifestWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindApacStorageManifestByGrossAmount returns every apac storage manifest matching the gross amount.
func (s *Store) FindApacStorageManifestByGrossAmount(ctx context.Context, grossAmount float64) ([]ApacStorageManifest, error) {
	const q = `SELECT manifest_no, storage_ref, sum_insured, gross_weight_kg, cargo_class, gross_amount
		FROM qnm.apac_storage_manifest WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageManifestByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageManifest
	for rows.Next() {
		var r ApacStorageManifest
		if err := rows.Scan(&r.ManifestNo, &r.StorageRef, &r.SumInsured, &r.GrossWeightKg, &r.CargoClass, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

