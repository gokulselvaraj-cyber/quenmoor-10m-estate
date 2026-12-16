// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetExclusionByExclusionNo returns every emea fleet exclusion matching the exclusion no.
func (s *Store) FindEmeaFleetExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]EmeaFleetExclusion, error) {
	const q = `SELECT exclusion_no, fleet_ref, insured_name, cargo_class, vessel_name, contact_email
		FROM qnm.emea_fleet_exclusion WHERE exclusion_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetExclusion
	for rows.Next() {
		var r EmeaFleetExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.FleetRef, &r.InsuredName, &r.CargoClass, &r.VesselName, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetExclusionWithinLimit4 reports on emea fleet exclusion when the vessel changes flag.
func IsEmeaFleetExclusionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExclusionWithinAuthority3 posts emea fleet exclusion when the surveyor report arrives.
func IsEmeaFleetExclusionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExclusionWithinLimit5 approves emea fleet exclusion when the vessel changes flag.
func IsEmeaFleetExclusionWithinLimit5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetExclusionWithinAppetite2 archives emea fleet exclusion for sanction screening.
func IsEmeaFleetExclusionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExclusionWithinAppetite3 reconciles emea fleet exclusion when the vessel changes flag.
func IsEmeaFleetExclusionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetExclusionWithinLimit6 archives emea fleet exclusion when the surveyor report arrives.
func IsEmeaFleetExclusionWithinLimit6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

