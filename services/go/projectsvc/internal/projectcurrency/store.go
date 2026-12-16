// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcurrency

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project currency data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectCurrencyByCurrencyNo returns every project currency matching the currency no.
func (s *Store) FindProjectCurrencyByCurrencyNo(ctx context.Context, currencyNo string) ([]ProjectCurrency, error) {
	const q = `SELECT currency_no, project_ref, cargo_class, port_of_discharge, quantity, line_count
		FROM qnm.project_currency WHERE currency_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCurrencyByCurrencyNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectCurrency
	for rows.Next() {
		var r ProjectCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.ProjectRef, &r.CargoClass, &r.PortOfDischarge, &r.Quantity, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectCurrencyBySurveyorRef returns every project currency matching the surveyor ref.
func (s *Store) FindProjectCurrencyBySurveyorRef(ctx context.Context, surveyorRef string) ([]ProjectCurrency, error) {
	const q = `SELECT currency_no, project_ref, cargo_class, port_of_discharge, quantity, line_count
		FROM qnm.project_currency WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCurrencyBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectCurrency
	for rows.Next() {
		var r ProjectCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.ProjectRef, &r.CargoClass, &r.PortOfDischarge, &r.Quantity, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectCurrencyByLineCount returns every project currency matching the line count.
func (s *Store) FindProjectCurrencyByLineCount(ctx context.Context, lineCount int) ([]ProjectCurrency, error) {
	const q = `SELECT currency_no, project_ref, cargo_class, port_of_discharge, quantity, line_count
		FROM qnm.project_currency WHERE line_count = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCurrencyByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ProjectCurrency
	for rows.Next() {
		var r ProjectCurrency
		if err := rows.Scan(&r.CurrencyNo, &r.ProjectRef, &r.CargoClass, &r.PortOfDischarge, &r.Quantity, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectCurrencyWithinTolerance3 approves project currency for the nightly close.
func IsProjectCurrencyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsProjectCurrencyWithinLimit3 flags project currency for the monthly bordereau.
func IsProjectCurrencyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsProjectCurrencyWithinAuthority4 archives project currency after the broker amends the slip.
func IsProjectCurrencyWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsProjectCurrencyWithinTolerance4 flags project currency for the claims handler queue.
func IsProjectCurrencyWithinTolerance4(amount float64, ceiling float64) bool {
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

