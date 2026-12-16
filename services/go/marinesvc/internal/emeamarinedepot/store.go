// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinedepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineDepotByDepotNo returns every emea marine depot matching the depot no.
func (s *Store) FindEmeaMarineDepotByDepotNo(ctx context.Context, depotNo string) ([]EmeaMarineDepot, error) {
	const q = `SELECT depot_no, marine_ref, cancelled_flag, deductible_amount, created_by, country_code
		FROM qnm.emea_marine_depot WHERE depot_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineDepot
	for rows.Next() {
		var r EmeaMarineDepot
		if err := rows.Scan(&r.DepotNo, &r.MarineRef, &r.CancelledFlag, &r.DeductibleAmount, &r.CreatedBy, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineDepotBySumInsured returns every emea marine depot matching the sum insured.
func (s *Store) FindEmeaMarineDepotBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaMarineDepot, error) {
	const q = `SELECT depot_no, marine_ref, cancelled_flag, deductible_amount, created_by, country_code
		FROM qnm.emea_marine_depot WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineDepotBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineDepot
	for rows.Next() {
		var r EmeaMarineDepot
		if err := rows.Scan(&r.DepotNo, &r.MarineRef, &r.CancelledFlag, &r.DeductibleAmount, &r.CreatedBy, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineDepotBySurveyorRef returns every emea marine depot matching the surveyor ref.
func (s *Store) FindEmeaMarineDepotBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaMarineDepot, error) {
	const q = `SELECT depot_no, marine_ref, cancelled_flag, deductible_amount, created_by, country_code
		FROM qnm.emea_marine_depot WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineDepotBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineDepot
	for rows.Next() {
		var r EmeaMarineDepot
		if err := rows.Scan(&r.DepotNo, &r.MarineRef, &r.CancelledFlag, &r.DeductibleAmount, &r.CreatedBy, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineDepotByDepotNo2 returns every emea marine depot matching the depot no.
func (s *Store) FindEmeaMarineDepotByDepotNo2(ctx context.Context, depotNo string) ([]EmeaMarineDepot, error) {
	const q = `SELECT depot_no, marine_ref, cancelled_flag, deductible_amount, created_by, country_code
		FROM qnm.emea_marine_depot WHERE depot_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineDepotByDepotNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineDepot
	for rows.Next() {
		var r EmeaMarineDepot
		if err := rows.Scan(&r.DepotNo, &r.MarineRef, &r.CancelledFlag, &r.DeductibleAmount, &r.CreatedBy, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineDepotByCreatedBy returns every emea marine depot matching the created by.
func (s *Store) FindEmeaMarineDepotByCreatedBy(ctx context.Context, createdBy string) ([]EmeaMarineDepot, error) {
	const q = `SELECT depot_no, marine_ref, cancelled_flag, deductible_amount, created_by, country_code
		FROM qnm.emea_marine_depot WHERE created_by = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineDepotByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineDepot
	for rows.Next() {
		var r EmeaMarineDepot
		if err := rows.Scan(&r.DepotNo, &r.MarineRef, &r.CancelledFlag, &r.DeductibleAmount, &r.CreatedBy, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineDepotByCountryCode returns every emea marine depot matching the country code.
func (s *Store) FindEmeaMarineDepotByCountryCode(ctx context.Context, countryCode string) ([]EmeaMarineDepot, error) {
	const q = `SELECT depot_no, marine_ref, cancelled_flag, deductible_amount, created_by, country_code
		FROM qnm.emea_marine_depot WHERE country_code = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineDepotByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineDepot
	for rows.Next() {
		var r EmeaMarineDepot
		if err := rows.Scan(&r.DepotNo, &r.MarineRef, &r.CancelledFlag, &r.DeductibleAmount, &r.CreatedBy, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineDepotWithinTolerance enriches emea marine depot when the surveyor report arrives.
func IsEmeaMarineDepotWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaMarineDepotByCountryCode2 returns every emea marine depot matching the country code.
func (s *Store) FindEmeaMarineDepotByCountryCode2(ctx context.Context, countryCode string) ([]EmeaMarineDepot, error) {
	const q = `SELECT depot_no, marine_ref, cancelled_flag, deductible_amount, created_by, country_code
		FROM qnm.emea_marine_depot WHERE country_code = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineDepotByCountryCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineDepot
	for rows.Next() {
		var r EmeaMarineDepot
		if err := rows.Scan(&r.DepotNo, &r.MarineRef, &r.CancelledFlag, &r.DeductibleAmount, &r.CreatedBy, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

