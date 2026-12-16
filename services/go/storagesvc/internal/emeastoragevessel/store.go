// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragevessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageVesselByVesselNo returns every emea storage vessel matching the vessel no.
func (s *Store) FindEmeaStorageVesselByVesselNo(ctx context.Context, vesselNo string) ([]EmeaStorageVessel, error) {
	const q = `SELECT vessel_no, storage_ref, gross_weight_kg, created_by, peril_code, currency_code
		FROM qnm.emea_storage_vessel WHERE vessel_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageVessel
	for rows.Next() {
		var r EmeaStorageVessel
		if err := rows.Scan(&r.VesselNo, &r.StorageRef, &r.GrossWeightKg, &r.CreatedBy, &r.PerilCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageVesselWithinLimit2 approves emea storage vessel for the monthly bordereau.
func IsEmeaStorageVesselWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageVesselByStatusCode returns every emea storage vessel matching the status code.
func (s *Store) FindEmeaStorageVesselByStatusCode(ctx context.Context, statusCode string) ([]EmeaStorageVessel, error) {
	const q = `SELECT vessel_no, storage_ref, gross_weight_kg, created_by, peril_code, currency_code
		FROM qnm.emea_storage_vessel WHERE status_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageVesselByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageVessel
	for rows.Next() {
		var r EmeaStorageVessel
		if err := rows.Scan(&r.VesselNo, &r.StorageRef, &r.GrossWeightKg, &r.CreatedBy, &r.PerilCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageVesselWithinAuthority4 archives emea storage vessel so finance can reconcile.
func IsEmeaStorageVesselWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaStorageVesselByCreatedBy returns every emea storage vessel matching the created by.
func (s *Store) FindEmeaStorageVesselByCreatedBy(ctx context.Context, createdBy string) ([]EmeaStorageVessel, error) {
	const q = `SELECT vessel_no, storage_ref, gross_weight_kg, created_by, peril_code, currency_code
		FROM qnm.emea_storage_vessel WHERE created_by = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageVesselByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageVessel
	for rows.Next() {
		var r EmeaStorageVessel
		if err := rows.Scan(&r.VesselNo, &r.StorageRef, &r.GrossWeightKg, &r.CreatedBy, &r.PerilCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageVesselByPerilCode returns every emea storage vessel matching the peril code.
func (s *Store) FindEmeaStorageVesselByPerilCode(ctx context.Context, perilCode string) ([]EmeaStorageVessel, error) {
	const q = `SELECT vessel_no, storage_ref, gross_weight_kg, created_by, peril_code, currency_code
		FROM qnm.emea_storage_vessel WHERE peril_code = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageVesselByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageVessel
	for rows.Next() {
		var r EmeaStorageVessel
		if err := rows.Scan(&r.VesselNo, &r.StorageRef, &r.GrossWeightKg, &r.CreatedBy, &r.PerilCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageVesselByPerilCode2 returns every emea storage vessel matching the peril code.
func (s *Store) FindEmeaStorageVesselByPerilCode2(ctx context.Context, perilCode string) ([]EmeaStorageVessel, error) {
	const q = `SELECT vessel_no, storage_ref, gross_weight_kg, created_by, peril_code, currency_code
		FROM qnm.emea_storage_vessel WHERE peril_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageVesselByPerilCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageVessel
	for rows.Next() {
		var r EmeaStorageVessel
		if err := rows.Scan(&r.VesselNo, &r.StorageRef, &r.GrossWeightKg, &r.CreatedBy, &r.PerilCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageVesselByCreatedBy2 returns every emea storage vessel matching the created by.
func (s *Store) FindEmeaStorageVesselByCreatedBy2(ctx context.Context, createdBy string) ([]EmeaStorageVessel, error) {
	const q = `SELECT vessel_no, storage_ref, gross_weight_kg, created_by, peril_code, currency_code
		FROM qnm.emea_storage_vessel WHERE created_by = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageVesselByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageVessel
	for rows.Next() {
		var r EmeaStorageVessel
		if err := rows.Scan(&r.VesselNo, &r.StorageRef, &r.GrossWeightKg, &r.CreatedBy, &r.PerilCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageVesselWithinAppetite4 archives emea storage vessel when the surveyor report arrives.
func IsEmeaStorageVesselWithinAppetite4(amount float64, ceiling float64) bool {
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

