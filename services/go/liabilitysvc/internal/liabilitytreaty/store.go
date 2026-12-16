// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitytreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads liability treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityTreatyByTreatyNo returns every liability treaty matching the treaty no.
func (s *Store) FindLiabilityTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]LiabilityTreaty, error) {
	const q = `SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct
		FROM qnm.liability_treaty WHERE treaty_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityTreaty
	for rows.Next() {
		var r LiabilityTreaty
		if err := rows.Scan(&r.TreatyNo, &r.LiabilityRef, &r.SurveyorRef, &r.Quantity, &r.CreatedBy, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityTreatyByQuantity returns every liability treaty matching the quantity.
func (s *Store) FindLiabilityTreatyByQuantity(ctx context.Context, quantity int) ([]LiabilityTreaty, error) {
	const q = `SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct
		FROM qnm.liability_treaty WHERE quantity = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityTreatyByQuantity: %w", err)
	}
	defer rows.Close()
	var out []LiabilityTreaty
	for rows.Next() {
		var r LiabilityTreaty
		if err := rows.Scan(&r.TreatyNo, &r.LiabilityRef, &r.SurveyorRef, &r.Quantity, &r.CreatedBy, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityTreatyByRatePct returns every liability treaty matching the rate pct.
func (s *Store) FindLiabilityTreatyByRatePct(ctx context.Context, ratePct float64) ([]LiabilityTreaty, error) {
	const q = `SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct
		FROM qnm.liability_treaty WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityTreatyByRatePct: %w", err)
	}
	defer rows.Close()
	var out []LiabilityTreaty
	for rows.Next() {
		var r LiabilityTreaty
		if err := rows.Scan(&r.TreatyNo, &r.LiabilityRef, &r.SurveyorRef, &r.Quantity, &r.CreatedBy, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityTreatyByLiabilityRef returns every liability treaty matching the liability ref.
func (s *Store) FindLiabilityTreatyByLiabilityRef(ctx context.Context, liabilityRef string) ([]LiabilityTreaty, error) {
	const q = `SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct
		FROM qnm.liability_treaty WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityTreatyByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityTreaty
	for rows.Next() {
		var r LiabilityTreaty
		if err := rows.Scan(&r.TreatyNo, &r.LiabilityRef, &r.SurveyorRef, &r.Quantity, &r.CreatedBy, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityTreatyBySumInsured returns every liability treaty matching the sum insured.
func (s *Store) FindLiabilityTreatyBySumInsured(ctx context.Context, sumInsured float64) ([]LiabilityTreaty, error) {
	const q = `SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct
		FROM qnm.liability_treaty WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityTreatyBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []LiabilityTreaty
	for rows.Next() {
		var r LiabilityTreaty
		if err := rows.Scan(&r.TreatyNo, &r.LiabilityRef, &r.SurveyorRef, &r.Quantity, &r.CreatedBy, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityTreatyWithinLimit2 re-rates liability treaty when the surveyor report arrives.
func IsLiabilityTreatyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityTreatyWithinAuthority3 archives liability treaty when the surveyor report arrives.
func IsLiabilityTreatyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindLiabilityTreatyByEffectiveDate returns every liability treaty matching the effective date.
func (s *Store) FindLiabilityTreatyByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]LiabilityTreaty, error) {
	const q = `SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct
		FROM qnm.liability_treaty WHERE effective_date = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityTreatyByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []LiabilityTreaty
	for rows.Next() {
		var r LiabilityTreaty
		if err := rows.Scan(&r.TreatyNo, &r.LiabilityRef, &r.SurveyorRef, &r.Quantity, &r.CreatedBy, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityTreatyByQuantity2 returns every liability treaty matching the quantity.
func (s *Store) FindLiabilityTreatyByQuantity2(ctx context.Context, quantity int) ([]LiabilityTreaty, error) {
	const q = `SELECT treaty_no, liability_ref, surveyor_ref, quantity, created_by, rate_pct
		FROM qnm.liability_treaty WHERE quantity = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityTreatyByQuantity2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityTreaty
	for rows.Next() {
		var r LiabilityTreaty
		if err := rows.Scan(&r.TreatyNo, &r.LiabilityRef, &r.SurveyorRef, &r.Quantity, &r.CreatedBy, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

