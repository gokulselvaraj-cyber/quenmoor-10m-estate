// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreCancellationByCancellationNo returns every emea offshore cancellation matching the cancellation no.
func (s *Store) FindEmeaOffshoreCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]EmeaOffshoreCancellation, error) {
	const q = `SELECT cancellation_no, offshore_ref, gross_amount, line_count, priority, sum_insured
		FROM qnm.emea_offshore_cancellation WHERE cancellation_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCancellation
	for rows.Next() {
		var r EmeaOffshoreCancellation
		if err := rows.Scan(&r.CancellationNo, &r.OffshoreRef, &r.GrossAmount, &r.LineCount, &r.Priority, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreCancellationByCurrencyCode returns every emea offshore cancellation matching the currency code.
func (s *Store) FindEmeaOffshoreCancellationByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaOffshoreCancellation, error) {
	const q = `SELECT cancellation_no, offshore_ref, gross_amount, line_count, priority, sum_insured
		FROM qnm.emea_offshore_cancellation WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCancellationByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCancellation
	for rows.Next() {
		var r EmeaOffshoreCancellation
		if err := rows.Scan(&r.CancellationNo, &r.OffshoreRef, &r.GrossAmount, &r.LineCount, &r.Priority, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreCancellationWithinLimit2 loads emea offshore cancellation for sanction screening.
func IsEmeaOffshoreCancellationWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreCancellationByPriority returns every emea offshore cancellation matching the priority.
func (s *Store) FindEmeaOffshoreCancellationByPriority(ctx context.Context, priority int) ([]EmeaOffshoreCancellation, error) {
	const q = `SELECT cancellation_no, offshore_ref, gross_amount, line_count, priority, sum_insured
		FROM qnm.emea_offshore_cancellation WHERE priority = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreCancellationByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCancellation
	for rows.Next() {
		var r EmeaOffshoreCancellation
		if err := rows.Scan(&r.CancellationNo, &r.OffshoreRef, &r.GrossAmount, &r.LineCount, &r.Priority, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreCancellationWithinTolerance3 allocates emea offshore cancellation for the monthly bordereau.
func IsEmeaOffshoreCancellationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCancellationWithinAuthority6 enriches emea offshore cancellation after the broker amends the slip.
func IsEmeaOffshoreCancellationWithinAuthority6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

