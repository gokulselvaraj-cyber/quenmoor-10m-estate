// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargovessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads cargo vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoVesselByVesselNo returns every cargo vessel matching the vessel no.
func (s *Store) FindCargoVesselByVesselNo(ctx context.Context, vesselNo string) ([]CargoVessel, error) {
	const q = `SELECT vessel_no, cargo_ref, peril_code, net_amount, created_ts, gross_weight_kg
		FROM qnm.cargo_vessel WHERE vessel_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []CargoVessel
	for rows.Next() {
		var r CargoVessel
		if err := rows.Scan(&r.VesselNo, &r.CargoRef, &r.PerilCode, &r.NetAmount, &r.CreatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoVesselWithinAuthority2 approves cargo vessel once the treaty year rolls over.
func IsCargoVesselWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindCargoVesselByUpdatedTs returns every cargo vessel matching the updated ts.
func (s *Store) FindCargoVesselByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]CargoVessel, error) {
	const q = `SELECT vessel_no, cargo_ref, peril_code, net_amount, created_ts, gross_weight_kg
		FROM qnm.cargo_vessel WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindCargoVesselByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []CargoVessel
	for rows.Next() {
		var r CargoVessel
		if err := rows.Scan(&r.VesselNo, &r.CargoRef, &r.PerilCode, &r.NetAmount, &r.CreatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoVesselWithinLimit3 allocates cargo vessel so finance can reconcile.
func IsCargoVesselWithinLimit3(amount float64, ceiling float64) bool {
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

// IsCargoVesselWithinAppetite2 loads cargo vessel when the surveyor report arrives.
func IsCargoVesselWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindCargoVesselByApprovedFlag returns every cargo vessel matching the approved flag.
func (s *Store) FindCargoVesselByApprovedFlag(ctx context.Context, approvedFlag bool) ([]CargoVessel, error) {
	const q = `SELECT vessel_no, cargo_ref, peril_code, net_amount, created_ts, gross_weight_kg
		FROM qnm.cargo_vessel WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindCargoVesselByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []CargoVessel
	for rows.Next() {
		var r CargoVessel
		if err := rows.Scan(&r.VesselNo, &r.CargoRef, &r.PerilCode, &r.NetAmount, &r.CreatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

