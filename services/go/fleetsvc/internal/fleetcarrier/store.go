// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetcarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetCarrierByCarrierNo returns every fleet carrier matching the carrier no.
func (s *Store) FindFleetCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]FleetCarrier, error) {
	const q = `SELECT carrier_no, fleet_ref, sum_insured, contact_email, cancelled_flag, insured_name
		FROM qnm.fleet_carrier WHERE carrier_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []FleetCarrier
	for rows.Next() {
		var r FleetCarrier
		if err := rows.Scan(&r.CarrierNo, &r.FleetRef, &r.SumInsured, &r.ContactEmail, &r.CancelledFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetCarrierWithinLimit extracts fleet carrier when the surveyor report arrives.
func IsFleetCarrierWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetCarrierWithinAuthority3 posts fleet carrier ahead of the audit cut-off.
func IsFleetCarrierWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsFleetCarrierWithinLimit2 reports on fleet carrier for sanction screening.
func IsFleetCarrierWithinLimit2(amount float64, ceiling float64) bool {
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

