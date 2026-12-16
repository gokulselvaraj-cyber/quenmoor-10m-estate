// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagemanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageManifestByManifestNo returns every storage manifest matching the manifest no.
func (s *Store) FindStorageManifestByManifestNo(ctx context.Context, manifestNo string) ([]StorageManifest, error) {
	const q = `SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount
		FROM qnm.storage_manifest WHERE manifest_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []StorageManifest
	for rows.Next() {
		var r StorageManifest
		if err := rows.Scan(&r.ManifestNo, &r.StorageRef, &r.CargoClass, &r.SurveyorRef, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageManifestWithinAuthority loads storage manifest once the treaty year rolls over.
func IsStorageManifestWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageManifestWithinAuthority2 archives storage manifest when the vessel changes flag.
func IsStorageManifestWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindStorageManifestByManifestNo2 returns every storage manifest matching the manifest no.
func (s *Store) FindStorageManifestByManifestNo2(ctx context.Context, manifestNo string) ([]StorageManifest, error) {
	const q = `SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount
		FROM qnm.storage_manifest WHERE manifest_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageManifestByManifestNo2: %w", err)
	}
	defer rows.Close()
	var out []StorageManifest
	for rows.Next() {
		var r StorageManifest
		if err := rows.Scan(&r.ManifestNo, &r.StorageRef, &r.CargoClass, &r.SurveyorRef, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageManifestByCreatedBy returns every storage manifest matching the created by.
func (s *Store) FindStorageManifestByCreatedBy(ctx context.Context, createdBy string) ([]StorageManifest, error) {
	const q = `SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount
		FROM qnm.storage_manifest WHERE created_by = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindStorageManifestByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []StorageManifest
	for rows.Next() {
		var r StorageManifest
		if err := rows.Scan(&r.ManifestNo, &r.StorageRef, &r.CargoClass, &r.SurveyorRef, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageManifestWithinAuthority3 re-rates storage manifest ahead of the audit cut-off.
func IsStorageManifestWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsStorageManifestWithinLimit2 loads storage manifest for the quarter-end accrual.
func IsStorageManifestWithinLimit2(amount float64, ceiling float64) bool {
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

// FindStorageManifestByRemarks returns every storage manifest matching the remarks.
func (s *Store) FindStorageManifestByRemarks(ctx context.Context, remarks string) ([]StorageManifest, error) {
	const q = `SELECT manifest_no, storage_ref, cargo_class, surveyor_ref, remarks, net_amount
		FROM qnm.storage_manifest WHERE remarks = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindStorageManifestByRemarks: %w", err)
	}
	defer rows.Close()
	var out []StorageManifest
	for rows.Next() {
		var r StorageManifest
		if err := rows.Scan(&r.ManifestNo, &r.StorageRef, &r.CargoClass, &r.SurveyorRef, &r.Remarks, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

