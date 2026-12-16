// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilitycurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac liability currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilityCurrencyByCurrencyNo returns every apac liability currency matching the currency no.
func (s *Store) FindApacLiabilityCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]ApacLiabilityCurrency, error) {
	const q = `SELECT currency_no, liability_ref, created_ts, cargo_class, sum_insured, rate_pct
		FROM qnm.apac_liability_currency WHERE currency_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityCurrency
	for rows.Next() {
		var r ApacLiabilityCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.LiabilityRef, &r.CreatedTs, &r.CargoClass, &r.SumInsured, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityCurrencyWithinTolerance4 posts apac liability currency once the treaty year rolls over.
func IsApacLiabilityCurrencyWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacLiabilityCurrencyWithinLimit3 approves apac liability currency for the quarter-end accrual.
func IsApacLiabilityCurrencyWithinLimit3(amount float64, ceiling float64) bool {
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

// FindApacLiabilityCurrencyByTreatyRef returns every apac liability currency matching the treaty ref.
func (s *Store) FindApacLiabilityCurrencyByTreatyRef(ctx context.Context, treatyRef string) ([]ApacLiabilityCurrency, error) {
	const q = `SELECT currency_no, liability_ref, created_ts, cargo_class, sum_insured, rate_pct
		FROM qnm.apac_liability_currency WHERE treaty_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityCurrencyByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityCurrency
	for rows.Next() {
		var r ApacLiabilityCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.LiabilityRef, &r.CreatedTs, &r.CargoClass, &r.SumInsured, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityCurrencyWithinAppetite2 extracts apac liability currency for the nightly close.
func IsApacLiabilityCurrencyWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindApacLiabilityCurrencyByTreatyRef2 returns every apac liability currency matching the treaty ref.
func (s *Store) FindApacLiabilityCurrencyByTreatyRef2(ctx context.Context, treatyRef string) ([]ApacLiabilityCurrency, error) {
	const q = `SELECT currency_no, liability_ref, created_ts, cargo_class, sum_insured, rate_pct
		FROM qnm.apac_liability_currency WHERE treaty_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityCurrencyByTreatyRef2: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityCurrency
	for rows.Next() {
		var r ApacLiabilityCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.LiabilityRef, &r.CreatedTs, &r.CargoClass, &r.SumInsured, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

