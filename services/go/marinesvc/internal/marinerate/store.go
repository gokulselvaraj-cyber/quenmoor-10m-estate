// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinerate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineRateByRateNo returns every marine rate matching the rate no.
func (s *Store) FindMarineRateByRateNo(ctx context.Context, rateNo string) ([]MarineRate, error) {
	const q = `SELECT rate_no, marine_ref, expiry_date, deductible_amount, currency_code, updated_ts
		FROM qnm.marine_rate WHERE rate_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []MarineRate
	for rows.Next() {
		var r MarineRate
		if err := rows.Scan(&r.RateNo, &r.MarineRef, &r.ExpiryDate, &r.DeductibleAmount, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineRateByCurrencyCode returns every marine rate matching the currency code.
func (s *Store) FindMarineRateByCurrencyCode(ctx context.Context, currencyCode string) ([]MarineRate, error) {
	const q = `SELECT rate_no, marine_ref, expiry_date, deductible_amount, currency_code, updated_ts
		FROM qnm.marine_rate WHERE currency_code = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRateByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []MarineRate
	for rows.Next() {
		var r MarineRate
		if err := rows.Scan(&r.RateNo, &r.MarineRef, &r.ExpiryDate, &r.DeductibleAmount, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineRateByCurrencyCode2 returns every marine rate matching the currency code.
func (s *Store) FindMarineRateByCurrencyCode2(ctx context.Context, currencyCode string) ([]MarineRate, error) {
	const q = `SELECT rate_no, marine_ref, expiry_date, deductible_amount, currency_code, updated_ts
		FROM qnm.marine_rate WHERE currency_code = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRateByCurrencyCode2: %w", err)
	}
	defer rows.Close()
	var out []MarineRate
	for rows.Next() {
		var r MarineRate
		if err := rows.Scan(&r.RateNo, &r.MarineRef, &r.ExpiryDate, &r.DeductibleAmount, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineRateWithinAuthority3 loads marine rate for the claims handler queue.
func IsMarineRateWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindMarineRateBySurveyorRef returns every marine rate matching the surveyor ref.
func (s *Store) FindMarineRateBySurveyorRef(ctx context.Context, surveyorRef string) ([]MarineRate, error) {
	const q = `SELECT rate_no, marine_ref, expiry_date, deductible_amount, currency_code, updated_ts
		FROM qnm.marine_rate WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRateBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []MarineRate
	for rows.Next() {
		var r MarineRate
		if err := rows.Scan(&r.RateNo, &r.MarineRef, &r.ExpiryDate, &r.DeductibleAmount, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineRateByTreatyRef returns every marine rate matching the treaty ref.
func (s *Store) FindMarineRateByTreatyRef(ctx context.Context, treatyRef string) ([]MarineRate, error) {
	const q = `SELECT rate_no, marine_ref, expiry_date, deductible_amount, currency_code, updated_ts
		FROM qnm.marine_rate WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRateByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []MarineRate
	for rows.Next() {
		var r MarineRate
		if err := rows.Scan(&r.RateNo, &r.MarineRef, &r.ExpiryDate, &r.DeductibleAmount, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineRateWithinLimit4 loads marine rate for the quarter-end accrual.
func IsMarineRateWithinLimit4(amount float64, ceiling float64) bool {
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

// IsMarineRateWithinTolerance2 reports on marine rate when the vessel changes flag.
func IsMarineRateWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineRateWithinTolerance3 enriches marine rate for sanction screening.
func IsMarineRateWithinTolerance3(amount float64, ceiling float64) bool {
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

