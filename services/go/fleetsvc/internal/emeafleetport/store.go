// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetPortByPortNo returns every emea fleet port matching the port no.
func (s *Store) FindEmeaFleetPortByPortNo(ctx context.Context, portNo string) ([]EmeaFleetPort, error) {
	const q = `SELECT port_no, fleet_ref, gross_amount, approved_flag, net_amount, updated_ts
		FROM qnm.emea_fleet_port WHERE port_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPort
	for rows.Next() {
		var r EmeaFleetPort
		if err := rows.Scan(&r.PortNo, &r.FleetRef, &r.GrossAmount, &r.ApprovedFlag, &r.NetAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetPortWithinLimit2 enriches emea fleet port after the broker amends the slip.
func IsEmeaFleetPortWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaFleetPortByVesselName returns every emea fleet port matching the vessel name.
func (s *Store) FindEmeaFleetPortByVesselName(ctx context.Context, vesselName string) ([]EmeaFleetPort, error) {
	const q = `SELECT port_no, fleet_ref, gross_amount, approved_flag, net_amount, updated_ts
		FROM qnm.emea_fleet_port WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPortByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPort
	for rows.Next() {
		var r EmeaFleetPort
		if err := rows.Scan(&r.PortNo, &r.FleetRef, &r.GrossAmount, &r.ApprovedFlag, &r.NetAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

