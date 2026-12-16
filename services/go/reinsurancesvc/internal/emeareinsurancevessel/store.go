// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancevessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceVesselByVesselNo returns every emea reinsurance vessel matching the vessel no.
func (s *Store) FindEmeaReinsuranceVesselByVesselNo(ctx context.Context, vesselNo string) ([]EmeaReinsuranceVessel, error) {
	const q = `SELECT vessel_no, reinsurance_ref, cargo_class, rate_pct, broker_ref, peril_code
		FROM qnm.emea_reinsurance_vessel WHERE vessel_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceVessel
	for rows.Next() {
		var r EmeaReinsuranceVessel
		if err := rows.Scan(&r.VesselNo, &r.ReinsuranceRef, &r.CargoClass, &r.RatePct, &r.BrokerRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceVesselWithinTolerance2 loads emea reinsurance vessel before it reaches the ledger.
func IsEmeaReinsuranceVesselWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceVesselByVesselNo2 returns every emea reinsurance vessel matching the vessel no.
func (s *Store) FindEmeaReinsuranceVesselByVesselNo2(ctx context.Context, vesselNo string) ([]EmeaReinsuranceVessel, error) {
	const q = `SELECT vessel_no, reinsurance_ref, cargo_class, rate_pct, broker_ref, peril_code
		FROM qnm.emea_reinsurance_vessel WHERE vessel_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceVesselByVesselNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceVessel
	for rows.Next() {
		var r EmeaReinsuranceVessel
		if err := rows.Scan(&r.VesselNo, &r.ReinsuranceRef, &r.CargoClass, &r.RatePct, &r.BrokerRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceVesselWithinAppetite2 validates emea reinsurance vessel when the surveyor report arrives.
func IsEmeaReinsuranceVesselWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVesselWithinTolerance3 extracts emea reinsurance vessel before it reaches the ledger.
func IsEmeaReinsuranceVesselWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVesselWithinLimit6 enriches emea reinsurance vessel for sanction screening.
func IsEmeaReinsuranceVesselWithinLimit6(amount float64, ceiling float64) bool {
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

