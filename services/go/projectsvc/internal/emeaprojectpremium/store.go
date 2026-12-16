// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectpremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea project premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectPremiumByPremiumNo returns every emea project premium matching the premium no.
func (s *Store) FindEmeaProjectPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]EmeaProjectPremium, error) {
	const q = `SELECT premium_no, project_ref, settlement_date, country_code, expiry_date, voyage_ref
		FROM qnm.emea_project_premium WHERE premium_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPremium
	for rows.Next() {
		var r EmeaProjectPremium
		if err := rows.Scan(&r.PremiumNo, &r.ProjectRef, &r.SettlementDate, &r.CountryCode, &r.ExpiryDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectPremiumByExpiryDate returns every emea project premium matching the expiry date.
func (s *Store) FindEmeaProjectPremiumByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaProjectPremium, error) {
	const q = `SELECT premium_no, project_ref, settlement_date, country_code, expiry_date, voyage_ref
		FROM qnm.emea_project_premium WHERE expiry_date = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPremiumByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPremium
	for rows.Next() {
		var r EmeaProjectPremium
		if err := rows.Scan(&r.PremiumNo, &r.ProjectRef, &r.SettlementDate, &r.CountryCode, &r.ExpiryDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectPremiumByPremiumNo2 returns every emea project premium matching the premium no.
func (s *Store) FindEmeaProjectPremiumByPremiumNo2(ctx context.Context, premiumNo string) ([]EmeaProjectPremium, error) {
	const q = `SELECT premium_no, project_ref, settlement_date, country_code, expiry_date, voyage_ref
		FROM qnm.emea_project_premium WHERE premium_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPremiumByPremiumNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPremium
	for rows.Next() {
		var r EmeaProjectPremium
		if err := rows.Scan(&r.PremiumNo, &r.ProjectRef, &r.SettlementDate, &r.CountryCode, &r.ExpiryDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectPremiumWithinAppetite3 loads emea project premium for the quarter-end accrual.
func IsEmeaProjectPremiumWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectPremiumByNetAmount returns every emea project premium matching the net amount.
func (s *Store) FindEmeaProjectPremiumByNetAmount(ctx context.Context, netAmount float64) ([]EmeaProjectPremium, error) {
	const q = `SELECT premium_no, project_ref, settlement_date, country_code, expiry_date, voyage_ref
		FROM qnm.emea_project_premium WHERE net_amount = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPremiumByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPremium
	for rows.Next() {
		var r EmeaProjectPremium
		if err := rows.Scan(&r.PremiumNo, &r.ProjectRef, &r.SettlementDate, &r.CountryCode, &r.ExpiryDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectPremiumWithinLimit2 flags emea project premium after the broker amends the slip.
func IsEmeaProjectPremiumWithinLimit2(amount float64, ceiling float64) bool {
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

