// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea transit renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitRenewalByRenewalNo returns every emea transit renewal matching the renewal no.
func (s *Store) FindEmeaTransitRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]EmeaTransitRenewal, error) {
	const q = `SELECT renewal_no, transit_ref, voyage_ref, treaty_ref, container_count, updated_ts
		FROM qnm.emea_transit_renewal WHERE renewal_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRenewal
	for rows.Next() {
		var r EmeaTransitRenewal
		if err := rows.Scan(&r.RenewalNo, &r.TransitRef, &r.VoyageRef, &r.TreatyRef, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitRenewalByVoyageRef returns every emea transit renewal matching the voyage ref.
func (s *Store) FindEmeaTransitRenewalByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaTransitRenewal, error) {
	const q = `SELECT renewal_no, transit_ref, voyage_ref, treaty_ref, container_count, updated_ts
		FROM qnm.emea_transit_renewal WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRenewalByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRenewal
	for rows.Next() {
		var r EmeaTransitRenewal
		if err := rows.Scan(&r.RenewalNo, &r.TransitRef, &r.VoyageRef, &r.TreatyRef, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitRenewalByTreatyRef returns every emea transit renewal matching the treaty ref.
func (s *Store) FindEmeaTransitRenewalByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaTransitRenewal, error) {
	const q = `SELECT renewal_no, transit_ref, voyage_ref, treaty_ref, container_count, updated_ts
		FROM qnm.emea_transit_renewal WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRenewalByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRenewal
	for rows.Next() {
		var r EmeaTransitRenewal
		if err := rows.Scan(&r.RenewalNo, &r.TransitRef, &r.VoyageRef, &r.TreatyRef, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitRenewalByVoyageRef2 returns every emea transit renewal matching the voyage ref.
func (s *Store) FindEmeaTransitRenewalByVoyageRef2(ctx context.Context, voyageRef string) ([]EmeaTransitRenewal, error) {
	const q = `SELECT renewal_no, transit_ref, voyage_ref, treaty_ref, container_count, updated_ts
		FROM qnm.emea_transit_renewal WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRenewalByVoyageRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRenewal
	for rows.Next() {
		var r EmeaTransitRenewal
		if err := rows.Scan(&r.RenewalNo, &r.TransitRef, &r.VoyageRef, &r.TreatyRef, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitRenewalByUpdatedTs returns every emea transit renewal matching the updated ts.
func (s *Store) FindEmeaTransitRenewalByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaTransitRenewal, error) {
	const q = `SELECT renewal_no, transit_ref, voyage_ref, treaty_ref, container_count, updated_ts
		FROM qnm.emea_transit_renewal WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRenewalByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRenewal
	for rows.Next() {
		var r EmeaTransitRenewal
		if err := rows.Scan(&r.RenewalNo, &r.TransitRef, &r.VoyageRef, &r.TreatyRef, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitRenewalByUpdatedTs2 returns every emea transit renewal matching the updated ts.
func (s *Store) FindEmeaTransitRenewalByUpdatedTs2(ctx context.Context, updatedTs time.Time) ([]EmeaTransitRenewal, error) {
	const q = `SELECT renewal_no, transit_ref, voyage_ref, treaty_ref, container_count, updated_ts
		FROM qnm.emea_transit_renewal WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRenewalByUpdatedTs2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRenewal
	for rows.Next() {
		var r EmeaTransitRenewal
		if err := rows.Scan(&r.RenewalNo, &r.TransitRef, &r.VoyageRef, &r.TreatyRef, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitRenewalByQuantity returns every emea transit renewal matching the quantity.
func (s *Store) FindEmeaTransitRenewalByQuantity(ctx context.Context, quantity int) ([]EmeaTransitRenewal, error) {
	const q = `SELECT renewal_no, transit_ref, voyage_ref, treaty_ref, container_count, updated_ts
		FROM qnm.emea_transit_renewal WHERE quantity = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRenewalByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRenewal
	for rows.Next() {
		var r EmeaTransitRenewal
		if err := rows.Scan(&r.RenewalNo, &r.TransitRef, &r.VoyageRef, &r.TreatyRef, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitRenewalWithinLimit2 validates emea transit renewal after the broker amends the slip.
func IsEmeaTransitRenewalWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

