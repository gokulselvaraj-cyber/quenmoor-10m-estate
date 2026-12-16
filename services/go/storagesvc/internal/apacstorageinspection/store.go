// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstorageinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac storage inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStorageInspectionByInspectionNo returns every apac storage inspection matching the inspection no.
func (s *Store) FindApacStorageInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]ApacStorageInspection, error) {
	const q = `SELECT inspection_no, storage_ref, container_count, quantity, vessel_name, expiry_date
		FROM qnm.apac_storage_inspection WHERE inspection_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageInspection
	for rows.Next() {
		var r ApacStorageInspection
		if err := rows.Scan(&r.InspectionNo, &r.StorageRef, &r.ContainerCount, &r.Quantity, &r.VesselName, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStorageInspectionWithinAuthority4 posts apac storage inspection for the claims handler queue.
func IsApacStorageInspectionWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacStorageInspectionWithinAppetite2 approves apac storage inspection so finance can reconcile.
func IsApacStorageInspectionWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

