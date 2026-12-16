// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitExposureByExposureNo returns every emea transit exposure matching the exposure no.
func (s *Store) FindEmeaTransitExposureByExposureNo(ctx context.Context, exposureNo string) ([]EmeaTransitExposure, error) {
	const q = `SELECT exposure_no, transit_ref, lien_flag, created_by, gross_weight_kg, reserve_amount
		FROM qnm.emea_transit_exposure WHERE exposure_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitExposure
	for rows.Next() {
		var r EmeaTransitExposure
		if err := rows.Scan(&r.ExposureNo, &r.TransitRef, &r.LienFlag, &r.CreatedBy, &r.GrossWeightKg, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitExposureByTransitRef returns every emea transit exposure matching the transit ref.
func (s *Store) FindEmeaTransitExposureByTransitRef(ctx context.Context, transitRef string) ([]EmeaTransitExposure, error) {
	const q = `SELECT exposure_no, transit_ref, lien_flag, created_by, gross_weight_kg, reserve_amount
		FROM qnm.emea_transit_exposure WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitExposureByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitExposure
	for rows.Next() {
		var r EmeaTransitExposure
		if err := rows.Scan(&r.ExposureNo, &r.TransitRef, &r.LienFlag, &r.CreatedBy, &r.GrossWeightKg, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitExposureWithinLimit5 allocates emea transit exposure for the monthly bordereau.
func IsEmeaTransitExposureWithinLimit5(amount float64, ceiling float64) bool {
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

