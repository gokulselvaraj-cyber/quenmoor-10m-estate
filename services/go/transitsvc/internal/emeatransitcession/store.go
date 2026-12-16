// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitcession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitCessionByCessionNo returns every emea transit cession matching the cession no.
func (s *Store) FindEmeaTransitCessionByCessionNo(ctx context.Context, cessionNo string) ([]EmeaTransitCession, error) {
	const q = `SELECT cession_no, transit_ref, created_by, vessel_name, remarks, created_ts
		FROM qnm.emea_transit_cession WHERE cession_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCession
	for rows.Next() {
		var r EmeaTransitCession
		if err := rows.Scan(&r.CessionNo, &r.TransitRef, &r.CreatedBy, &r.VesselName, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitCessionByVesselName returns every emea transit cession matching the vessel name.
func (s *Store) FindEmeaTransitCessionByVesselName(ctx context.Context, vesselName string) ([]EmeaTransitCession, error) {
	const q = `SELECT cession_no, transit_ref, created_by, vessel_name, remarks, created_ts
		FROM qnm.emea_transit_cession WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCessionByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCession
	for rows.Next() {
		var r EmeaTransitCession
		if err := rows.Scan(&r.CessionNo, &r.TransitRef, &r.CreatedBy, &r.VesselName, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitCessionByBrokerRef returns every emea transit cession matching the broker ref.
func (s *Store) FindEmeaTransitCessionByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaTransitCession, error) {
	const q = `SELECT cession_no, transit_ref, created_by, vessel_name, remarks, created_ts
		FROM qnm.emea_transit_cession WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCessionByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCession
	for rows.Next() {
		var r EmeaTransitCession
		if err := rows.Scan(&r.CessionNo, &r.TransitRef, &r.CreatedBy, &r.VesselName, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitCessionByContainerCount returns every emea transit cession matching the container count.
func (s *Store) FindEmeaTransitCessionByContainerCount(ctx context.Context, containerCount int) ([]EmeaTransitCession, error) {
	const q = `SELECT cession_no, transit_ref, created_by, vessel_name, remarks, created_ts
		FROM qnm.emea_transit_cession WHERE container_count = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCessionByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCession
	for rows.Next() {
		var r EmeaTransitCession
		if err := rows.Scan(&r.CessionNo, &r.TransitRef, &r.CreatedBy, &r.VesselName, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitCessionWithinAppetite2 allocates emea transit cession once the treaty year rolls over.
func IsEmeaTransitCessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaTransitCessionByCreatedBy returns every emea transit cession matching the created by.
func (s *Store) FindEmeaTransitCessionByCreatedBy(ctx context.Context, createdBy string) ([]EmeaTransitCession, error) {
	const q = `SELECT cession_no, transit_ref, created_by, vessel_name, remarks, created_ts
		FROM qnm.emea_transit_cession WHERE created_by = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCessionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCession
	for rows.Next() {
		var r EmeaTransitCession
		if err := rows.Scan(&r.CessionNo, &r.TransitRef, &r.CreatedBy, &r.VesselName, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitCessionWithinTolerance5 posts emea transit cession for the claims handler queue.
func IsEmeaTransitCessionWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaTransitCessionByLienFlag returns every emea transit cession matching the lien flag.
func (s *Store) FindEmeaTransitCessionByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaTransitCession, error) {
	const q = `SELECT cession_no, transit_ref, created_by, vessel_name, remarks, created_ts
		FROM qnm.emea_transit_cession WHERE lien_flag = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCessionByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCession
	for rows.Next() {
		var r EmeaTransitCession
		if err := rows.Scan(&r.CessionNo, &r.TransitRef, &r.CreatedBy, &r.VesselName, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

