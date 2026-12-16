// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecoverage

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea storage coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageCoverageByCoverageNo returns every emea storage coverage matching the coverage no.
func (s *Store) FindEmeaStorageCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]EmeaStorageCoverage, error) {
	const q = `SELECT coverage_no, storage_ref, voyage_ref, status_code, created_ts, gross_amount
		FROM qnm.emea_storage_coverage WHERE coverage_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCoverage
	for rows.Next() {
		var r EmeaStorageCoverage
		if err := rows.Scan(&r.CoverageNo, &r.StorageRef, &r.VoyageRef, &r.StatusCode, &r.CreatedTs, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCoverageByVesselName returns every emea storage coverage matching the vessel name.
func (s *Store) FindEmeaStorageCoverageByVesselName(ctx context.Context, vesselName string) ([]EmeaStorageCoverage, error) {
	const q = `SELECT coverage_no, storage_ref, voyage_ref, status_code, created_ts, gross_amount
		FROM qnm.emea_storage_coverage WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCoverageByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCoverage
	for rows.Next() {
		var r EmeaStorageCoverage
		if err := rows.Scan(&r.CoverageNo, &r.StorageRef, &r.VoyageRef, &r.StatusCode, &r.CreatedTs, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCoverageByExpiryDate returns every emea storage coverage matching the expiry date.
func (s *Store) FindEmeaStorageCoverageByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaStorageCoverage, error) {
	const q = `SELECT coverage_no, storage_ref, voyage_ref, status_code, created_ts, gross_amount
		FROM qnm.emea_storage_coverage WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCoverageByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCoverage
	for rows.Next() {
		var r EmeaStorageCoverage
		if err := rows.Scan(&r.CoverageNo, &r.StorageRef, &r.VoyageRef, &r.StatusCode, &r.CreatedTs, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCoverageByExpiryDate2 returns every emea storage coverage matching the expiry date.
func (s *Store) FindEmeaStorageCoverageByExpiryDate2(ctx context.Context, expiryDate time.Time) ([]EmeaStorageCoverage, error) {
	const q = `SELECT coverage_no, storage_ref, voyage_ref, status_code, created_ts, gross_amount
		FROM qnm.emea_storage_coverage WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCoverageByExpiryDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCoverage
	for rows.Next() {
		var r EmeaStorageCoverage
		if err := rows.Scan(&r.CoverageNo, &r.StorageRef, &r.VoyageRef, &r.StatusCode, &r.CreatedTs, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

