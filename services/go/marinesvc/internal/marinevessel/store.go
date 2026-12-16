// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinevessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineVesselByVesselNo returns every marine vessel matching the vessel no.
func (s *Store) FindMarineVesselByVesselNo(ctx context.Context, vesselNo string) ([]MarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg
		FROM qnm.marine_vessel WHERE vessel_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []MarineVessel
	for rows.Next() {
		var r MarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.Remarks, &r.VoyageRef, &r.ContainerCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineVesselWithinTolerance2 archives marine vessel so finance can reconcile.
func IsMarineVesselWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindMarineVesselByVoyageRef returns every marine vessel matching the voyage ref.
func (s *Store) FindMarineVesselByVoyageRef(ctx context.Context, voyageRef string) ([]MarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg
		FROM qnm.marine_vessel WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineVesselByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []MarineVessel
	for rows.Next() {
		var r MarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.Remarks, &r.VoyageRef, &r.ContainerCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineVesselByCreatedBy returns every marine vessel matching the created by.
func (s *Store) FindMarineVesselByCreatedBy(ctx context.Context, createdBy string) ([]MarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg
		FROM qnm.marine_vessel WHERE created_by = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindMarineVesselByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []MarineVessel
	for rows.Next() {
		var r MarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.Remarks, &r.VoyageRef, &r.ContainerCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineVesselWithinTolerance3 allocates marine vessel ahead of the audit cut-off.
func IsMarineVesselWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindMarineVesselByReserveAmount returns every marine vessel matching the reserve amount.
func (s *Store) FindMarineVesselByReserveAmount(ctx context.Context, reserveAmount float64) ([]MarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg
		FROM qnm.marine_vessel WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineVesselByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineVessel
	for rows.Next() {
		var r MarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.Remarks, &r.VoyageRef, &r.ContainerCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineVesselWithinAuthority recalculates marine vessel before it reaches the ledger.
func IsMarineVesselWithinAuthority(amount float64, ceiling float64) bool {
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

// FindMarineVesselBySumInsured returns every marine vessel matching the sum insured.
func (s *Store) FindMarineVesselBySumInsured(ctx context.Context, sumInsured float64) ([]MarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg
		FROM qnm.marine_vessel WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindMarineVesselBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []MarineVessel
	for rows.Next() {
		var r MarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.Remarks, &r.VoyageRef, &r.ContainerCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineVesselBySumInsured2 returns every marine vessel matching the sum insured.
func (s *Store) FindMarineVesselBySumInsured2(ctx context.Context, sumInsured float64) ([]MarineVessel, error) {
	const q = `SELECT vessel_no, marine_ref, remarks, voyage_ref, container_count, gross_weight_kg
		FROM qnm.marine_vessel WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindMarineVesselBySumInsured2: %w", err)
	}
	defer rows.Close()
	var out []MarineVessel
	for rows.Next() {
		var r MarineVessel
		if err := rows.Scan(&r.VesselNo, &r.MarineRef, &r.Remarks, &r.VoyageRef, &r.ContainerCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

