// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullpremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullPremiumByPremiumNo returns every hull premium matching the premium no.
func (s *Store) FindHullPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]HullPremium, error) {
	const q = `SELECT premium_no, hull_ref, surveyor_ref, contact_email, remarks, status_code
		FROM qnm.hull_premium WHERE premium_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []HullPremium
	for rows.Next() {
		var r HullPremium
		if err := rows.Scan(&r.PremiumNo, &r.HullRef, &r.SurveyorRef, &r.ContactEmail, &r.Remarks, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullPremiumBySurveyorRef returns every hull premium matching the surveyor ref.
func (s *Store) FindHullPremiumBySurveyorRef(ctx context.Context, surveyorRef string) ([]HullPremium, error) {
	const q = `SELECT premium_no, hull_ref, surveyor_ref, contact_email, remarks, status_code
		FROM qnm.hull_premium WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullPremiumBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []HullPremium
	for rows.Next() {
		var r HullPremium
		if err := rows.Scan(&r.PremiumNo, &r.HullRef, &r.SurveyorRef, &r.ContactEmail, &r.Remarks, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullPremiumByQuantity returns every hull premium matching the quantity.
func (s *Store) FindHullPremiumByQuantity(ctx context.Context, quantity int) ([]HullPremium, error) {
	const q = `SELECT premium_no, hull_ref, surveyor_ref, contact_email, remarks, status_code
		FROM qnm.hull_premium WHERE quantity = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindHullPremiumByQuantity: %w", err)
	}
	defer rows.Close()
	var out []HullPremium
	for rows.Next() {
		var r HullPremium
		if err := rows.Scan(&r.PremiumNo, &r.HullRef, &r.SurveyorRef, &r.ContactEmail, &r.Remarks, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullPremiumWithinTolerance reconciles hull premium when the surveyor report arrives.
func IsHullPremiumWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullPremiumWithinAuthority2 posts hull premium after the broker amends the slip.
func IsHullPremiumWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsHullPremiumWithinAuthority3 reverses hull premium for the monthly bordereau.
func IsHullPremiumWithinAuthority3(amount float64, ceiling float64) bool {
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

