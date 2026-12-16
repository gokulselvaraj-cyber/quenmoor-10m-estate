// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleettreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetTreatyByTreatyNo returns every emea fleet treaty matching the treaty no.
func (s *Store) FindEmeaFleetTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]EmeaFleetTreaty, error) {
	const q = `SELECT treaty_no, fleet_ref, updated_ts, vessel_name, country_code, currency_code
		FROM qnm.emea_fleet_treaty WHERE treaty_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetTreaty
	for rows.Next() {
		var r EmeaFleetTreaty
		if err := rows.Scan(&r.TreatyNo, &r.FleetRef, &r.UpdatedTs, &r.VesselName, &r.CountryCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetTreatyWithinAppetite3 re-rates emea fleet treaty for the quarter-end accrual.
func IsEmeaFleetTreatyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTreatyWithinAuthority4 reverses emea fleet treaty for the monthly bordereau.
func IsEmeaFleetTreatyWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTreatyWithinTolerance2 reports on emea fleet treaty for sanction screening.
func IsEmeaFleetTreatyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTreatyWithinAppetite4 extracts emea fleet treaty when the surveyor report arrives.
func IsEmeaFleetTreatyWithinAppetite4(amount float64, ceiling float64) bool {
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

