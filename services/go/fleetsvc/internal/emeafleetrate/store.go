// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetRateByRateNo returns every emea fleet rate matching the rate no.
func (s *Store) FindEmeaFleetRateByRateNo(ctx context.Context, rateNo string) ([]EmeaFleetRate, error) {
	const q = `SELECT rate_no, fleet_ref, rate_pct, status_code, port_of_loading, country_code
		FROM qnm.emea_fleet_rate WHERE rate_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRate
	for rows.Next() {
		var r EmeaFleetRate
		if err := rows.Scan(&r.RateNo, &r.FleetRef, &r.RatePct, &r.StatusCode, &r.PortOfLoading, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetRateWithinAppetite2 re-rates emea fleet rate for sanction screening.
func IsEmeaFleetRateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRateWithinLimit4 loads emea fleet rate for the claims handler queue.
func IsEmeaFleetRateWithinLimit4(amount float64, ceiling float64) bool {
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

