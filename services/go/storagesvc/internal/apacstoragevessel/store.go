// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragevessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac storage vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStorageVesselByVesselNo returns every apac storage vessel matching the vessel no.
func (s *Store) FindApacStorageVesselByVesselNo(ctx context.Context, vesselNo string) ([]ApacStorageVessel, error) {
	const q = `SELECT vessel_no, storage_ref, gross_amount, port_of_discharge, peril_code, gross_weight_kg
		FROM qnm.apac_storage_vessel WHERE vessel_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageVessel
	for rows.Next() {
		var r ApacStorageVessel
		if err := rows.Scan(&r.VesselNo, &r.StorageRef, &r.GrossAmount, &r.PortOfDischarge, &r.PerilCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStorageVesselWithinTolerance4 reports on apac storage vessel when the surveyor report arrives.
func IsApacStorageVesselWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindApacStorageVesselByLineCount returns every apac storage vessel matching the line count.
func (s *Store) FindApacStorageVesselByLineCount(ctx context.Context, lineCount int) ([]ApacStorageVessel, error) {
	const q = `SELECT vessel_no, storage_ref, gross_amount, port_of_discharge, peril_code, gross_weight_kg
		FROM qnm.apac_storage_vessel WHERE line_count = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageVesselByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageVessel
	for rows.Next() {
		var r ApacStorageVessel
		if err := rows.Scan(&r.VesselNo, &r.StorageRef, &r.GrossAmount, &r.PortOfDischarge, &r.PerilCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

