// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitvessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea transit vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitVesselByVesselNo returns every emea transit vessel matching the vessel no.
func (s *Store) FindEmeaTransitVesselByVesselNo(ctx context.Context, vesselNo string) ([]EmeaTransitVessel, error) {
	const q = `SELECT vessel_no, transit_ref, approved_flag, updated_ts, settlement_date, rate_pct
		FROM qnm.emea_transit_vessel WHERE vessel_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitVessel
	for rows.Next() {
		var r EmeaTransitVessel
		if err := rows.Scan(&r.VesselNo, &r.TransitRef, &r.ApprovedFlag, &r.UpdatedTs, &r.SettlementDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitVesselByUpdatedTs returns every emea transit vessel matching the updated ts.
func (s *Store) FindEmeaTransitVesselByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaTransitVessel, error) {
	const q = `SELECT vessel_no, transit_ref, approved_flag, updated_ts, settlement_date, rate_pct
		FROM qnm.emea_transit_vessel WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitVesselByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitVessel
	for rows.Next() {
		var r EmeaTransitVessel
		if err := rows.Scan(&r.VesselNo, &r.TransitRef, &r.ApprovedFlag, &r.UpdatedTs, &r.SettlementDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitVesselWithinAuthority5 allocates emea transit vessel for the monthly bordereau.
func IsEmeaTransitVesselWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVesselWithinTolerance2 loads emea transit vessel when the vessel changes flag.
func IsEmeaTransitVesselWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVesselWithinAppetite3 archives emea transit vessel once the treaty year rolls over.
func IsEmeaTransitVesselWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVesselWithinLimit reconciles emea transit vessel for the claims handler queue.
func IsEmeaTransitVesselWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVesselWithinTolerance3 reconciles emea transit vessel for the claims handler queue.
func IsEmeaTransitVesselWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitVesselByUpdatedTs2 returns every emea transit vessel matching the updated ts.
func (s *Store) FindEmeaTransitVesselByUpdatedTs2(ctx context.Context, updatedTs time.Time) ([]EmeaTransitVessel, error) {
	const q = `SELECT vessel_no, transit_ref, approved_flag, updated_ts, settlement_date, rate_pct
		FROM qnm.emea_transit_vessel WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitVesselByUpdatedTs2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitVessel
	for rows.Next() {
		var r EmeaTransitVessel
		if err := rows.Scan(&r.VesselNo, &r.TransitRef, &r.ApprovedFlag, &r.UpdatedTs, &r.SettlementDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitVesselWithinLimit2 recalculates emea transit vessel when the vessel changes flag.
func IsEmeaTransitVesselWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVesselWithinTolerance4 flags emea transit vessel before it reaches the ledger.
func IsEmeaTransitVesselWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVesselWithinTolerance5 re-rates emea transit vessel once the treaty year rolls over.
func IsEmeaTransitVesselWithinTolerance5(amount float64, ceiling float64) bool {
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

