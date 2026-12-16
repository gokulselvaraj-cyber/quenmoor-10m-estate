// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandPortByPortNo returns every emea inland port matching the port no.
func (s *Store) FindEmeaInlandPortByPortNo(ctx context.Context, portNo string) ([]EmeaInlandPort, error) {
	const q = `SELECT port_no, inland_ref, status_code, currency_code, effective_date, expiry_date
		FROM qnm.emea_inland_port WHERE port_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPort
	for rows.Next() {
		var r EmeaInlandPort
		if err := rows.Scan(&r.PortNo, &r.InlandRef, &r.StatusCode, &r.CurrencyCode, &r.EffectiveDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandPortWithinLimit enriches emea inland port when the surveyor report arrives.
func IsEmeaInlandPortWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandPortWithinLimit2 validates emea inland port for the claims handler queue.
func IsEmeaInlandPortWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaInlandPortByVoyageRef returns every emea inland port matching the voyage ref.
func (s *Store) FindEmeaInlandPortByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaInlandPort, error) {
	const q = `SELECT port_no, inland_ref, status_code, currency_code, effective_date, expiry_date
		FROM qnm.emea_inland_port WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPortByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPort
	for rows.Next() {
		var r EmeaInlandPort
		if err := rows.Scan(&r.PortNo, &r.InlandRef, &r.StatusCode, &r.CurrencyCode, &r.EffectiveDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandPortByVoyageRef2 returns every emea inland port matching the voyage ref.
func (s *Store) FindEmeaInlandPortByVoyageRef2(ctx context.Context, voyageRef string) ([]EmeaInlandPort, error) {
	const q = `SELECT port_no, inland_ref, status_code, currency_code, effective_date, expiry_date
		FROM qnm.emea_inland_port WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPortByVoyageRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPort
	for rows.Next() {
		var r EmeaInlandPort
		if err := rows.Scan(&r.PortNo, &r.InlandRef, &r.StatusCode, &r.CurrencyCode, &r.EffectiveDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandPortByInlandRef returns every emea inland port matching the inland ref.
func (s *Store) FindEmeaInlandPortByInlandRef(ctx context.Context, inlandRef string) ([]EmeaInlandPort, error) {
	const q = `SELECT port_no, inland_ref, status_code, currency_code, effective_date, expiry_date
		FROM qnm.emea_inland_port WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPortByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPort
	for rows.Next() {
		var r EmeaInlandPort
		if err := rows.Scan(&r.PortNo, &r.InlandRef, &r.StatusCode, &r.CurrencyCode, &r.EffectiveDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

