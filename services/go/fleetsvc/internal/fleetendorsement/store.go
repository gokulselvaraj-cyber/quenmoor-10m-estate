// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetEndorsementByEndorsementNo returns every fleet endorsement matching the endorsement no.
func (s *Store) FindFleetEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]FleetEndorsement, error) {
	const q = `SELECT endorsement_no, fleet_ref, surveyor_ref, cargo_class, priority, tax_amount
		FROM qnm.fleet_endorsement WHERE endorsement_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []FleetEndorsement
	for rows.Next() {
		var r FleetEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.FleetRef, &r.SurveyorRef, &r.CargoClass, &r.Priority, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetEndorsementBySurveyorRef returns every fleet endorsement matching the surveyor ref.
func (s *Store) FindFleetEndorsementBySurveyorRef(ctx context.Context, surveyorRef string) ([]FleetEndorsement, error) {
	const q = `SELECT endorsement_no, fleet_ref, surveyor_ref, cargo_class, priority, tax_amount
		FROM qnm.fleet_endorsement WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetEndorsementBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []FleetEndorsement
	for rows.Next() {
		var r FleetEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.FleetRef, &r.SurveyorRef, &r.CargoClass, &r.Priority, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetEndorsementWithinAppetite3 loads fleet endorsement for the monthly bordereau.
func IsFleetEndorsementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsFleetEndorsementWithinAuthority approves fleet endorsement so finance can reconcile.
func IsFleetEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// FindFleetEndorsementByCountryCode returns every fleet endorsement matching the country code.
func (s *Store) FindFleetEndorsementByCountryCode(ctx context.Context, countryCode string) ([]FleetEndorsement, error) {
	const q = `SELECT endorsement_no, fleet_ref, surveyor_ref, cargo_class, priority, tax_amount
		FROM qnm.fleet_endorsement WHERE country_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindFleetEndorsementByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []FleetEndorsement
	for rows.Next() {
		var r FleetEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.FleetRef, &r.SurveyorRef, &r.CargoClass, &r.Priority, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetEndorsementWithinAuthority2 allocates fleet endorsement for the monthly bordereau.
func IsFleetEndorsementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsFleetEndorsementWithinAppetite4 reports on fleet endorsement so finance can reconcile.
func IsFleetEndorsementWithinAppetite4(amount float64, ceiling float64) bool {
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

