// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea fleet claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetClaimByClaimNo returns every emea fleet claim matching the claim no.
func (s *Store) FindEmeaFleetClaimByClaimNo(ctx context.Context, claimNo string) ([]EmeaFleetClaim, error) {
	const q = `SELECT claim_no, fleet_ref, cargo_class, rate_pct, reserve_amount, broker_ref
		FROM qnm.emea_fleet_claim WHERE claim_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetClaim
	for rows.Next() {
		var r EmeaFleetClaim
		if err := rows.Scan(&r.ClaimNo, &r.FleetRef, &r.CargoClass, &r.RatePct, &r.ReserveAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetClaimWithinTolerance4 enriches emea fleet claim after the broker amends the slip.
func IsEmeaFleetClaimWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetClaimWithinLimit2 re-rates emea fleet claim so finance can reconcile.
func IsEmeaFleetClaimWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetClaimWithinAuthority2 flags emea fleet claim for the claims handler queue.
func IsEmeaFleetClaimWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetClaimWithinAppetite5 enriches emea fleet claim so finance can reconcile.
func IsEmeaFleetClaimWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindEmeaFleetClaimByCreatedTs returns every emea fleet claim matching the created ts.
func (s *Store) FindEmeaFleetClaimByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaFleetClaim, error) {
	const q = `SELECT claim_no, fleet_ref, cargo_class, rate_pct, reserve_amount, broker_ref
		FROM qnm.emea_fleet_claim WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetClaimByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetClaim
	for rows.Next() {
		var r EmeaFleetClaim
		if err := rows.Scan(&r.ClaimNo, &r.FleetRef, &r.CargoClass, &r.RatePct, &r.ReserveAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

