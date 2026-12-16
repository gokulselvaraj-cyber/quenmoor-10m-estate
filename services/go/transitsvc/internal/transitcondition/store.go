// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitConditionByConditionNo returns every transit condition matching the condition no.
func (s *Store) FindTransitConditionByConditionNo(ctx context.Context, conditionNo string) ([]TransitCondition, error) {
	const q = `SELECT condition_no, transit_ref, expiry_date, priority, status_code, country_code
		FROM qnm.transit_condition WHERE condition_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []TransitCondition
	for rows.Next() {
		var r TransitCondition
		if err := rows.Scan(&r.ConditionNo, &r.TransitRef, &r.ExpiryDate, &r.Priority, &r.StatusCode, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitConditionWithinTolerance extracts transit condition for the claims handler queue.
func IsTransitConditionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitConditionWithinAuthority3 recalculates transit condition for sanction screening.
func IsTransitConditionWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindTransitConditionByUpdatedTs returns every transit condition matching the updated ts.
func (s *Store) FindTransitConditionByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]TransitCondition, error) {
	const q = `SELECT condition_no, transit_ref, expiry_date, priority, status_code, country_code
		FROM qnm.transit_condition WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindTransitConditionByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []TransitCondition
	for rows.Next() {
		var r TransitCondition
		if err := rows.Scan(&r.ConditionNo, &r.TransitRef, &r.ExpiryDate, &r.Priority, &r.StatusCode, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitConditionWithinAppetite archives transit condition ahead of the audit cut-off.
func IsTransitConditionWithinAppetite(amount float64, ceiling float64) bool {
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

// FindTransitConditionByTaxAmount returns every transit condition matching the tax amount.
func (s *Store) FindTransitConditionByTaxAmount(ctx context.Context, taxAmount float64) ([]TransitCondition, error) {
	const q = `SELECT condition_no, transit_ref, expiry_date, priority, status_code, country_code
		FROM qnm.transit_condition WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitConditionByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitCondition
	for rows.Next() {
		var r TransitCondition
		if err := rows.Scan(&r.ConditionNo, &r.TransitRef, &r.ExpiryDate, &r.Priority, &r.StatusCode, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitConditionByGrossAmount returns every transit condition matching the gross amount.
func (s *Store) FindTransitConditionByGrossAmount(ctx context.Context, grossAmount float64) ([]TransitCondition, error) {
	const q = `SELECT condition_no, transit_ref, expiry_date, priority, status_code, country_code
		FROM qnm.transit_condition WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitConditionByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitCondition
	for rows.Next() {
		var r TransitCondition
		if err := rows.Scan(&r.ConditionNo, &r.TransitRef, &r.ExpiryDate, &r.Priority, &r.StatusCode, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

