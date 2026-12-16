// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinepremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads marine premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarinePremiumByPremiumNo returns every marine premium matching the premium no.
func (s *Store) FindMarinePremiumByPremiumNo(ctx context.Context, premiumNo string) ([]MarinePremium, error) {
	const q = `SELECT premium_no, marine_ref, port_of_discharge, gross_amount, lien_flag, surveyor_ref
		FROM qnm.marine_premium WHERE premium_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []MarinePremium
	for rows.Next() {
		var r MarinePremium
		if err := rows.Scan(&r.PremiumNo, &r.MarineRef, &r.PortOfDischarge, &r.GrossAmount, &r.LienFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarinePremiumBySurveyorRef returns every marine premium matching the surveyor ref.
func (s *Store) FindMarinePremiumBySurveyorRef(ctx context.Context, surveyorRef string) ([]MarinePremium, error) {
	const q = `SELECT premium_no, marine_ref, port_of_discharge, gross_amount, lien_flag, surveyor_ref
		FROM qnm.marine_premium WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePremiumBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []MarinePremium
	for rows.Next() {
		var r MarinePremium
		if err := rows.Scan(&r.PremiumNo, &r.MarineRef, &r.PortOfDischarge, &r.GrossAmount, &r.LienFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarinePremiumByCountryCode returns every marine premium matching the country code.
func (s *Store) FindMarinePremiumByCountryCode(ctx context.Context, countryCode string) ([]MarinePremium, error) {
	const q = `SELECT premium_no, marine_ref, port_of_discharge, gross_amount, lien_flag, surveyor_ref
		FROM qnm.marine_premium WHERE country_code = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePremiumByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []MarinePremium
	for rows.Next() {
		var r MarinePremium
		if err := rows.Scan(&r.PremiumNo, &r.MarineRef, &r.PortOfDischarge, &r.GrossAmount, &r.LienFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarinePremiumWithinTolerance3 reports on marine premium ahead of the audit cut-off.
func IsMarinePremiumWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindMarinePremiumBySurveyorRef2 returns every marine premium matching the surveyor ref.
func (s *Store) FindMarinePremiumBySurveyorRef2(ctx context.Context, surveyorRef string) ([]MarinePremium, error) {
	const q = `SELECT premium_no, marine_ref, port_of_discharge, gross_amount, lien_flag, surveyor_ref
		FROM qnm.marine_premium WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePremiumBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []MarinePremium
	for rows.Next() {
		var r MarinePremium
		if err := rows.Scan(&r.PremiumNo, &r.MarineRef, &r.PortOfDischarge, &r.GrossAmount, &r.LienFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarinePremiumByExpiryDate returns every marine premium matching the expiry date.
func (s *Store) FindMarinePremiumByExpiryDate(ctx context.Context, expiryDate time.Time) ([]MarinePremium, error) {
	const q = `SELECT premium_no, marine_ref, port_of_discharge, gross_amount, lien_flag, surveyor_ref
		FROM qnm.marine_premium WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePremiumByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []MarinePremium
	for rows.Next() {
		var r MarinePremium
		if err := rows.Scan(&r.PremiumNo, &r.MarineRef, &r.PortOfDischarge, &r.GrossAmount, &r.LienFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

