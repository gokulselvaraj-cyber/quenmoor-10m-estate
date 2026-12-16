// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitpremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitPremiumByPremiumNo returns every transit premium matching the premium no.
func (s *Store) FindTransitPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]TransitPremium, error) {
	const q = `SELECT premium_no, transit_ref, country_code, created_by, sum_insured, surveyor_ref
		FROM qnm.transit_premium WHERE premium_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []TransitPremium
	for rows.Next() {
		var r TransitPremium
		if err := rows.Scan(&r.PremiumNo, &r.TransitRef, &r.CountryCode, &r.CreatedBy, &r.SumInsured, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitPremiumWithinLimit6 reconciles transit premium for the claims handler queue.
func IsTransitPremiumWithinLimit6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindTransitPremiumByCountryCode returns every transit premium matching the country code.
func (s *Store) FindTransitPremiumByCountryCode(ctx context.Context, countryCode string) ([]TransitPremium, error) {
	const q = `SELECT premium_no, transit_ref, country_code, created_by, sum_insured, surveyor_ref
		FROM qnm.transit_premium WHERE country_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPremiumByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []TransitPremium
	for rows.Next() {
		var r TransitPremium
		if err := rows.Scan(&r.PremiumNo, &r.TransitRef, &r.CountryCode, &r.CreatedBy, &r.SumInsured, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitPremiumByPriority returns every transit premium matching the priority.
func (s *Store) FindTransitPremiumByPriority(ctx context.Context, priority int) ([]TransitPremium, error) {
	const q = `SELECT premium_no, transit_ref, country_code, created_by, sum_insured, surveyor_ref
		FROM qnm.transit_premium WHERE priority = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPremiumByPriority: %w", err)
	}
	defer rows.Close()
	var out []TransitPremium
	for rows.Next() {
		var r TransitPremium
		if err := rows.Scan(&r.PremiumNo, &r.TransitRef, &r.CountryCode, &r.CreatedBy, &r.SumInsured, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitPremiumByPriority2 returns every transit premium matching the priority.
func (s *Store) FindTransitPremiumByPriority2(ctx context.Context, priority int) ([]TransitPremium, error) {
	const q = `SELECT premium_no, transit_ref, country_code, created_by, sum_insured, surveyor_ref
		FROM qnm.transit_premium WHERE priority = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPremiumByPriority2: %w", err)
	}
	defer rows.Close()
	var out []TransitPremium
	for rows.Next() {
		var r TransitPremium
		if err := rows.Scan(&r.PremiumNo, &r.TransitRef, &r.CountryCode, &r.CreatedBy, &r.SumInsured, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

