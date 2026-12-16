// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarinetreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac marine treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarineTreatyByTreatyNo returns every apac marine treaty matching the treaty no.
func (s *Store) FindApacMarineTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]ApacMarineTreaty, error) {
	const q = `SELECT treaty_no, marine_ref, country_code, peril_code, currency_code, status_code
		FROM qnm.apac_marine_treaty WHERE treaty_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineTreaty
	for rows.Next() {
		var r ApacMarineTreaty
		if err := rows.Scan(&r.TreatyNo, &r.MarineRef, &r.CountryCode, &r.PerilCode, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineTreatyWithinLimit4 recalculates apac marine treaty for the claims handler queue.
func IsApacMarineTreatyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacMarineTreatyWithinLimit5 reports on apac marine treaty for the quarter-end accrual.
func IsApacMarineTreatyWithinLimit5(amount float64, ceiling float64) bool {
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

// FindApacMarineTreatyByCurrencyCode returns every apac marine treaty matching the currency code.
func (s *Store) FindApacMarineTreatyByCurrencyCode(ctx context.Context, currencyCode string) ([]ApacMarineTreaty, error) {
	const q = `SELECT treaty_no, marine_ref, country_code, peril_code, currency_code, status_code
		FROM qnm.apac_marine_treaty WHERE currency_code = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineTreatyByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineTreaty
	for rows.Next() {
		var r ApacMarineTreaty
		if err := rows.Scan(&r.TreatyNo, &r.MarineRef, &r.CountryCode, &r.PerilCode, &r.CurrencyCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

