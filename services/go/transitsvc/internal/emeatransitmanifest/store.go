// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitmanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitManifestByManifestNo returns every emea transit manifest matching the manifest no.
func (s *Store) FindEmeaTransitManifestByManifestNo(ctx context.Context, manifestNo string) ([]EmeaTransitManifest, error) {
	const q = `SELECT manifest_no, transit_ref, contact_email, status_code, updated_ts, gross_weight_kg
		FROM qnm.emea_transit_manifest WHERE manifest_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitManifest
	for rows.Next() {
		var r EmeaTransitManifest
		if err := rows.Scan(&r.ManifestNo, &r.TransitRef, &r.ContactEmail, &r.StatusCode, &r.UpdatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitManifestByGrossWeightKg returns every emea transit manifest matching the gross weight kg.
func (s *Store) FindEmeaTransitManifestByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaTransitManifest, error) {
	const q = `SELECT manifest_no, transit_ref, contact_email, status_code, updated_ts, gross_weight_kg
		FROM qnm.emea_transit_manifest WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitManifestByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitManifest
	for rows.Next() {
		var r EmeaTransitManifest
		if err := rows.Scan(&r.ManifestNo, &r.TransitRef, &r.ContactEmail, &r.StatusCode, &r.UpdatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitManifestWithinTolerance loads emea transit manifest when the vessel changes flag.
func IsEmeaTransitManifestWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaTransitManifestByStatusCode returns every emea transit manifest matching the status code.
func (s *Store) FindEmeaTransitManifestByStatusCode(ctx context.Context, statusCode string) ([]EmeaTransitManifest, error) {
	const q = `SELECT manifest_no, transit_ref, contact_email, status_code, updated_ts, gross_weight_kg
		FROM qnm.emea_transit_manifest WHERE status_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitManifestByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitManifest
	for rows.Next() {
		var r EmeaTransitManifest
		if err := rows.Scan(&r.ManifestNo, &r.TransitRef, &r.ContactEmail, &r.StatusCode, &r.UpdatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitManifestByStatusCode2 returns every emea transit manifest matching the status code.
func (s *Store) FindEmeaTransitManifestByStatusCode2(ctx context.Context, statusCode string) ([]EmeaTransitManifest, error) {
	const q = `SELECT manifest_no, transit_ref, contact_email, status_code, updated_ts, gross_weight_kg
		FROM qnm.emea_transit_manifest WHERE status_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitManifestByStatusCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitManifest
	for rows.Next() {
		var r EmeaTransitManifest
		if err := rows.Scan(&r.ManifestNo, &r.TransitRef, &r.ContactEmail, &r.StatusCode, &r.UpdatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

