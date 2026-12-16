// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetAccumulationByAccumulationNo returns every emea fleet accumulation matching the accumulation no.
func (s *Store) FindEmeaFleetAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]EmeaFleetAccumulation, error) {
	const q = `SELECT accumulation_no, fleet_ref, vessel_name, quantity, surveyor_ref, expiry_date
		FROM qnm.emea_fleet_accumulation WHERE accumulation_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetAccumulation
	for rows.Next() {
		var r EmeaFleetAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.FleetRef, &r.VesselName, &r.Quantity, &r.SurveyorRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetAccumulationWithinAppetite2 loads emea fleet accumulation for the monthly bordereau.
func IsEmeaFleetAccumulationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAccumulationWithinAuthority3 posts emea fleet accumulation when the vessel changes flag.
func IsEmeaFleetAccumulationWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaFleetAccumulationWithinAppetite3 reconciles emea fleet accumulation for sanction screening.
func IsEmeaFleetAccumulationWithinAppetite3(amount float64, ceiling float64) bool {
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

