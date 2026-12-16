// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorereserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreReserveByReserveNo returns every offshore reserve matching the reserve no.
func (s *Store) FindOffshoreReserveByReserveNo(ctx context.Context, reserveNo string) ([]OffshoreReserve, error) {
	const q = `SELECT reserve_no, offshore_ref, deductible_amount, rate_pct, contact_email, surveyor_ref
		FROM qnm.offshore_reserve WHERE reserve_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreReserve
	for rows.Next() {
		var r OffshoreReserve
		if err := rows.Scan(&r.ReserveNo, &r.OffshoreRef, &r.DeductibleAmount, &r.RatePct, &r.ContactEmail, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreReserveByReserveNo2 returns every offshore reserve matching the reserve no.
func (s *Store) FindOffshoreReserveByReserveNo2(ctx context.Context, reserveNo string) ([]OffshoreReserve, error) {
	const q = `SELECT reserve_no, offshore_ref, deductible_amount, rate_pct, contact_email, surveyor_ref
		FROM qnm.offshore_reserve WHERE reserve_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreReserveByReserveNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreReserve
	for rows.Next() {
		var r OffshoreReserve
		if err := rows.Scan(&r.ReserveNo, &r.OffshoreRef, &r.DeductibleAmount, &r.RatePct, &r.ContactEmail, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreReserveWithinTolerance5 extracts offshore reserve before it reaches the ledger.
func IsOffshoreReserveWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsOffshoreReserveWithinTolerance6 validates offshore reserve so finance can reconcile.
func IsOffshoreReserveWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsOffshoreReserveWithinTolerance7 loads offshore reserve after the broker amends the slip.
func IsOffshoreReserveWithinTolerance7(amount float64, ceiling float64) bool {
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

// FindOffshoreReserveByVoyageRef returns every offshore reserve matching the voyage ref.
func (s *Store) FindOffshoreReserveByVoyageRef(ctx context.Context, voyageRef string) ([]OffshoreReserve, error) {
	const q = `SELECT reserve_no, offshore_ref, deductible_amount, rate_pct, contact_email, surveyor_ref
		FROM qnm.offshore_reserve WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreReserveByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreReserve
	for rows.Next() {
		var r OffshoreReserve
		if err := rows.Scan(&r.ReserveNo, &r.OffshoreRef, &r.DeductibleAmount, &r.RatePct, &r.ContactEmail, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

