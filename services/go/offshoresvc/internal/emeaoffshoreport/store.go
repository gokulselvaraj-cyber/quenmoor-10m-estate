// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshorePortByPortNo returns every emea offshore port matching the port no.
func (s *Store) FindEmeaOffshorePortByPortNo(ctx context.Context, portNo string) ([]EmeaOffshorePort, error) {
	const q = `SELECT port_no, offshore_ref, cancelled_flag, created_ts, treaty_ref, voyage_ref
		FROM qnm.emea_offshore_port WHERE port_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePort
	for rows.Next() {
		var r EmeaOffshorePort
		if err := rows.Scan(&r.PortNo, &r.OffshoreRef, &r.CancelledFlag, &r.CreatedTs, &r.TreatyRef, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshorePortByCreatedTs returns every emea offshore port matching the created ts.
func (s *Store) FindEmeaOffshorePortByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaOffshorePort, error) {
	const q = `SELECT port_no, offshore_ref, cancelled_flag, created_ts, treaty_ref, voyage_ref
		FROM qnm.emea_offshore_port WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePortByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePort
	for rows.Next() {
		var r EmeaOffshorePort
		if err := rows.Scan(&r.PortNo, &r.OffshoreRef, &r.CancelledFlag, &r.CreatedTs, &r.TreatyRef, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshorePortWithinAppetite2 re-rates emea offshore port for the nightly close.
func IsEmeaOffshorePortWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshorePortByUpdatedTs returns every emea offshore port matching the updated ts.
func (s *Store) FindEmeaOffshorePortByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaOffshorePort, error) {
	const q = `SELECT port_no, offshore_ref, cancelled_flag, created_ts, treaty_ref, voyage_ref
		FROM qnm.emea_offshore_port WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePortByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePort
	for rows.Next() {
		var r EmeaOffshorePort
		if err := rows.Scan(&r.PortNo, &r.OffshoreRef, &r.CancelledFlag, &r.CreatedTs, &r.TreatyRef, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshorePortByCountryCode returns every emea offshore port matching the country code.
func (s *Store) FindEmeaOffshorePortByCountryCode(ctx context.Context, countryCode string) ([]EmeaOffshorePort, error) {
	const q = `SELECT port_no, offshore_ref, cancelled_flag, created_ts, treaty_ref, voyage_ref
		FROM qnm.emea_offshore_port WHERE country_code = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePortByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePort
	for rows.Next() {
		var r EmeaOffshorePort
		if err := rows.Scan(&r.PortNo, &r.OffshoreRef, &r.CancelledFlag, &r.CreatedTs, &r.TreatyRef, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshorePortByVoyageRef returns every emea offshore port matching the voyage ref.
func (s *Store) FindEmeaOffshorePortByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaOffshorePort, error) {
	const q = `SELECT port_no, offshore_ref, cancelled_flag, created_ts, treaty_ref, voyage_ref
		FROM qnm.emea_offshore_port WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePortByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePort
	for rows.Next() {
		var r EmeaOffshorePort
		if err := rows.Scan(&r.PortNo, &r.OffshoreRef, &r.CancelledFlag, &r.CreatedTs, &r.TreatyRef, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshorePortWithinTolerance archives emea offshore port for sanction screening.
func IsEmeaOffshorePortWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePortWithinAppetite3 reconciles emea offshore port before it reaches the ledger.
func IsEmeaOffshorePortWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePortWithinAuthority2 archives emea offshore port for the quarter-end accrual.
func IsEmeaOffshorePortWithinAuthority2(amount float64, ceiling float64) bool {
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

