// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityvessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityVesselByVesselNo returns every emea liability vessel matching the vessel no.
func (s *Store) FindEmeaLiabilityVesselByVesselNo(ctx context.Context, vesselNo string) ([]EmeaLiabilityVessel, error) {
	const q = `SELECT vessel_no, liability_ref, lien_flag, treaty_ref, cancelled_flag, quantity
		FROM qnm.emea_liability_vessel WHERE vessel_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityVessel
	for rows.Next() {
		var r EmeaLiabilityVessel
		if err := rows.Scan(&r.VesselNo, &r.LiabilityRef, &r.LienFlag, &r.TreatyRef, &r.CancelledFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityVesselWithinAppetite3 re-rates emea liability vessel when the vessel changes flag.
func IsEmeaLiabilityVesselWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityVesselWithinAuthority loads emea liability vessel for the quarter-end accrual.
func IsEmeaLiabilityVesselWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityVesselByGrossWeightKg returns every emea liability vessel matching the gross weight kg.
func (s *Store) FindEmeaLiabilityVesselByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaLiabilityVessel, error) {
	const q = `SELECT vessel_no, liability_ref, lien_flag, treaty_ref, cancelled_flag, quantity
		FROM qnm.emea_liability_vessel WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityVesselByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityVessel
	for rows.Next() {
		var r EmeaLiabilityVessel
		if err := rows.Scan(&r.VesselNo, &r.LiabilityRef, &r.LienFlag, &r.TreatyRef, &r.CancelledFlag, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

