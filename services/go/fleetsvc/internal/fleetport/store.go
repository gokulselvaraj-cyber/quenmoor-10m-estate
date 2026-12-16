// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetport

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads fleet port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetPortByPortNo returns every fleet port matching the port no.
func (s *Store) FindFleetPortByPortNo(ctx context.Context, portNo string) ([]FleetPort, error) {
	const q = `SELECT port_no, fleet_ref, contact_email, expiry_date, peril_code, voyage_ref
		FROM qnm.fleet_port WHERE port_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []FleetPort
	for rows.Next() {
		var r FleetPort
		if err := rows.Scan(&r.PortNo, &r.FleetRef, &r.ContactEmail, &r.ExpiryDate, &r.PerilCode, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetPortByExpiryDate returns every fleet port matching the expiry date.
func (s *Store) FindFleetPortByExpiryDate(ctx context.Context, expiryDate time.Time) ([]FleetPort, error) {
	const q = `SELECT port_no, fleet_ref, contact_email, expiry_date, peril_code, voyage_ref
		FROM qnm.fleet_port WHERE expiry_date = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPortByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []FleetPort
	for rows.Next() {
		var r FleetPort
		if err := rows.Scan(&r.PortNo, &r.FleetRef, &r.ContactEmail, &r.ExpiryDate, &r.PerilCode, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

