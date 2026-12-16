// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagebordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageBordereauByBordereauNo returns every storage bordereau matching the bordereau no.
func (s *Store) FindStorageBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]StorageBordereau, error) {
	const q = `SELECT bordereau_no, storage_ref, vessel_name, line_count, port_of_discharge, voyage_ref
		FROM qnm.storage_bordereau WHERE bordereau_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []StorageBordereau
	for rows.Next() {
		var r StorageBordereau
		if err := rows.Scan(&r.BordereauNo, &r.StorageRef, &r.VesselName, &r.LineCount, &r.PortOfDischarge, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageBordereauWithinTolerance7 archives storage bordereau for the quarter-end accrual.
func IsStorageBordereauWithinTolerance7(amount float64, ceiling float64) bool {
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

// FindStorageBordereauByVesselName returns every storage bordereau matching the vessel name.
func (s *Store) FindStorageBordereauByVesselName(ctx context.Context, vesselName string) ([]StorageBordereau, error) {
	const q = `SELECT bordereau_no, storage_ref, vessel_name, line_count, port_of_discharge, voyage_ref
		FROM qnm.storage_bordereau WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindStorageBordereauByVesselName: %w", err)
	}
	defer rows.Close()
	var out []StorageBordereau
	for rows.Next() {
		var r StorageBordereau
		if err := rows.Scan(&r.BordereauNo, &r.StorageRef, &r.VesselName, &r.LineCount, &r.PortOfDischarge, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageBordereauWithinAuthority2 enriches storage bordereau after the broker amends the slip.
func IsStorageBordereauWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindStorageBordereauByRemarks returns every storage bordereau matching the remarks.
func (s *Store) FindStorageBordereauByRemarks(ctx context.Context, remarks string) ([]StorageBordereau, error) {
	const q = `SELECT bordereau_no, storage_ref, vessel_name, line_count, port_of_discharge, voyage_ref
		FROM qnm.storage_bordereau WHERE remarks = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindStorageBordereauByRemarks: %w", err)
	}
	defer rows.Close()
	var out []StorageBordereau
	for rows.Next() {
		var r StorageBordereau
		if err := rows.Scan(&r.BordereauNo, &r.StorageRef, &r.VesselName, &r.LineCount, &r.PortOfDischarge, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

