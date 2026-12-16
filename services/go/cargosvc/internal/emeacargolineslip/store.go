// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargolineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoLineslipByLineslipNo returns every emea cargo lineslip matching the lineslip no.
func (s *Store) FindEmeaCargoLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]EmeaCargoLineslip, error) {
	const q = `SELECT lineslip_no, cargo_ref, deductible_amount, gross_weight_kg, country_code, surveyor_ref
		FROM qnm.emea_cargo_lineslip WHERE lineslip_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoLineslip
	for rows.Next() {
		var r EmeaCargoLineslip
		if err := rows.Scan(&r.LineslipNo, &r.CargoRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.CountryCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoLineslipWithinTolerance5 posts emea cargo lineslip when the vessel changes flag.
func IsEmeaCargoLineslipWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaCargoLineslipByCargoRef returns every emea cargo lineslip matching the cargo ref.
func (s *Store) FindEmeaCargoLineslipByCargoRef(ctx context.Context, cargoRef string) ([]EmeaCargoLineslip, error) {
	const q = `SELECT lineslip_no, cargo_ref, deductible_amount, gross_weight_kg, country_code, surveyor_ref
		FROM qnm.emea_cargo_lineslip WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoLineslipByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoLineslip
	for rows.Next() {
		var r EmeaCargoLineslip
		if err := rows.Scan(&r.LineslipNo, &r.CargoRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.CountryCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoLineslipBySurveyorRef returns every emea cargo lineslip matching the surveyor ref.
func (s *Store) FindEmeaCargoLineslipBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaCargoLineslip, error) {
	const q = `SELECT lineslip_no, cargo_ref, deductible_amount, gross_weight_kg, country_code, surveyor_ref
		FROM qnm.emea_cargo_lineslip WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoLineslipBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoLineslip
	for rows.Next() {
		var r EmeaCargoLineslip
		if err := rows.Scan(&r.LineslipNo, &r.CargoRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.CountryCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoLineslipWithinLimit3 extracts emea cargo lineslip for sanction screening.
func IsEmeaCargoLineslipWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoLineslipWithinAppetite2 extracts emea cargo lineslip before it reaches the ledger.
func IsEmeaCargoLineslipWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoLineslipWithinTolerance6 enriches emea cargo lineslip so finance can reconcile.
func IsEmeaCargoLineslipWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindEmeaCargoLineslipByDeductibleAmount returns every emea cargo lineslip matching the deductible amount.
func (s *Store) FindEmeaCargoLineslipByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaCargoLineslip, error) {
	const q = `SELECT lineslip_no, cargo_ref, deductible_amount, gross_weight_kg, country_code, surveyor_ref
		FROM qnm.emea_cargo_lineslip WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoLineslipByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoLineslip
	for rows.Next() {
		var r EmeaCargoLineslip
		if err := rows.Scan(&r.LineslipNo, &r.CargoRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.CountryCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

