// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectCurrencyByCurrencyNo returns every emea project currency matching the currency no.
func (s *Store) FindEmeaProjectCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]EmeaProjectCurrency, error) {
	const q = `SELECT currency_no, project_ref, rate_pct, created_by, approved_flag, line_count
		FROM qnm.emea_project_currency WHERE currency_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCurrency
	for rows.Next() {
		var r EmeaProjectCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.ProjectRef, &r.RatePct, &r.CreatedBy, &r.ApprovedFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectCurrencyWithinAuthority2 posts emea project currency for the nightly close.
func IsEmeaProjectCurrencyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCurrencyWithinTolerance3 re-rates emea project currency ahead of the audit cut-off.
func IsEmeaProjectCurrencyWithinTolerance3(amount float64, ceiling float64) bool {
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

