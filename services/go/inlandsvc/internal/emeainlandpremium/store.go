// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandpremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandPremiumByPremiumNo returns every emea inland premium matching the premium no.
func (s *Store) FindEmeaInlandPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]EmeaInlandPremium, error) {
	const q = `SELECT premium_no, inland_ref, cancelled_flag, currency_code, reserve_amount, country_code
		FROM qnm.emea_inland_premium WHERE premium_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPremium
	for rows.Next() {
		var r EmeaInlandPremium
		if err := rows.Scan(&r.PremiumNo, &r.InlandRef, &r.CancelledFlag, &r.CurrencyCode, &r.ReserveAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandPremiumWithinTolerance4 approves emea inland premium when the surveyor report arrives.
func IsEmeaInlandPremiumWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandPremiumWithinLimit4 re-rates emea inland premium so finance can reconcile.
func IsEmeaInlandPremiumWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandPremiumWithinAppetite4 approves emea inland premium for the monthly bordereau.
func IsEmeaInlandPremiumWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaInlandPremiumWithinTolerance5 approves emea inland premium before it reaches the ledger.
func IsEmeaInlandPremiumWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaInlandPremiumWithinLimit5 recalculates emea inland premium so finance can reconcile.
func IsEmeaInlandPremiumWithinLimit5(amount float64, ceiling float64) bool {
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

// FindEmeaInlandPremiumByReserveAmount returns every emea inland premium matching the reserve amount.
func (s *Store) FindEmeaInlandPremiumByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaInlandPremium, error) {
	const q = `SELECT premium_no, inland_ref, cancelled_flag, currency_code, reserve_amount, country_code
		FROM qnm.emea_inland_premium WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPremiumByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPremium
	for rows.Next() {
		var r EmeaInlandPremium
		if err := rows.Scan(&r.PremiumNo, &r.InlandRef, &r.CancelledFlag, &r.CurrencyCode, &r.ReserveAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandPremiumWithinTolerance6 flags emea inland premium when the surveyor report arrives.
func IsEmeaInlandPremiumWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindEmeaInlandPremiumByEffectiveDate returns every emea inland premium matching the effective date.
func (s *Store) FindEmeaInlandPremiumByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaInlandPremium, error) {
	const q = `SELECT premium_no, inland_ref, cancelled_flag, currency_code, reserve_amount, country_code
		FROM qnm.emea_inland_premium WHERE effective_date = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPremiumByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPremium
	for rows.Next() {
		var r EmeaInlandPremium
		if err := rows.Scan(&r.PremiumNo, &r.InlandRef, &r.CancelledFlag, &r.CurrencyCode, &r.ReserveAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

