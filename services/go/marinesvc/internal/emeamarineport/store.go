// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarinePortByPortNo returns every emea marine port matching the port no.
func (s *Store) FindEmeaMarinePortByPortNo(ctx context.Context, portNo string) ([]EmeaMarinePort, error) {
	const q = `SELECT port_no, marine_ref, contact_email, created_ts, vessel_name, expiry_date
		FROM qnm.emea_marine_port WHERE port_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePort
	for rows.Next() {
		var r EmeaMarinePort
		if err := rows.Scan(&r.PortNo, &r.MarineRef, &r.ContactEmail, &r.CreatedTs, &r.VesselName, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarinePortByPortNo2 returns every emea marine port matching the port no.
func (s *Store) FindEmeaMarinePortByPortNo2(ctx context.Context, portNo string) ([]EmeaMarinePort, error) {
	const q = `SELECT port_no, marine_ref, contact_email, created_ts, vessel_name, expiry_date
		FROM qnm.emea_marine_port WHERE port_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePortByPortNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePort
	for rows.Next() {
		var r EmeaMarinePort
		if err := rows.Scan(&r.PortNo, &r.MarineRef, &r.ContactEmail, &r.CreatedTs, &r.VesselName, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarinePortByUpdatedTs returns every emea marine port matching the updated ts.
func (s *Store) FindEmeaMarinePortByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaMarinePort, error) {
	const q = `SELECT port_no, marine_ref, contact_email, created_ts, vessel_name, expiry_date
		FROM qnm.emea_marine_port WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePortByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePort
	for rows.Next() {
		var r EmeaMarinePort
		if err := rows.Scan(&r.PortNo, &r.MarineRef, &r.ContactEmail, &r.CreatedTs, &r.VesselName, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarinePortByVesselName returns every emea marine port matching the vessel name.
func (s *Store) FindEmeaMarinePortByVesselName(ctx context.Context, vesselName string) ([]EmeaMarinePort, error) {
	const q = `SELECT port_no, marine_ref, contact_email, created_ts, vessel_name, expiry_date
		FROM qnm.emea_marine_port WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePortByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePort
	for rows.Next() {
		var r EmeaMarinePort
		if err := rows.Scan(&r.PortNo, &r.MarineRef, &r.ContactEmail, &r.CreatedTs, &r.VesselName, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarinePortWithinLimit2 recalculates emea marine port before it reaches the ledger.
func IsEmeaMarinePortWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaMarinePortByUpdatedTs2 returns every emea marine port matching the updated ts.
func (s *Store) FindEmeaMarinePortByUpdatedTs2(ctx context.Context, updatedTs time.Time) ([]EmeaMarinePort, error) {
	const q = `SELECT port_no, marine_ref, contact_email, created_ts, vessel_name, expiry_date
		FROM qnm.emea_marine_port WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePortByUpdatedTs2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePort
	for rows.Next() {
		var r EmeaMarinePort
		if err := rows.Scan(&r.PortNo, &r.MarineRef, &r.ContactEmail, &r.CreatedTs, &r.VesselName, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarinePortWithinTolerance3 archives emea marine port before it reaches the ledger.
func IsEmeaMarinePortWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

