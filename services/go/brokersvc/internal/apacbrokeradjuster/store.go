// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokeradjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac broker adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerAdjusterByAdjusterNo returns every apac broker adjuster matching the adjuster no.
func (s *Store) FindApacBrokerAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]ApacBrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, reserve_amount, line_count, country_code, created_by
		FROM qnm.apac_broker_adjuster WHERE adjuster_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerAdjuster
	for rows.Next() {
		var r ApacBrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.ReserveAmount, &r.LineCount, &r.CountryCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerAdjusterByCreatedBy returns every apac broker adjuster matching the created by.
func (s *Store) FindApacBrokerAdjusterByCreatedBy(ctx context.Context, createdBy string) ([]ApacBrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, reserve_amount, line_count, country_code, created_by
		FROM qnm.apac_broker_adjuster WHERE created_by = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerAdjusterByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerAdjuster
	for rows.Next() {
		var r ApacBrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.ReserveAmount, &r.LineCount, &r.CountryCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerAdjusterByCreatedBy2 returns every apac broker adjuster matching the created by.
func (s *Store) FindApacBrokerAdjusterByCreatedBy2(ctx context.Context, createdBy string) ([]ApacBrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, reserve_amount, line_count, country_code, created_by
		FROM qnm.apac_broker_adjuster WHERE created_by = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerAdjusterByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerAdjuster
	for rows.Next() {
		var r ApacBrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.ReserveAmount, &r.LineCount, &r.CountryCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerAdjusterWithinAuthority2 loads apac broker adjuster for sanction screening.
func IsApacBrokerAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacBrokerAdjusterWithinAuthority3 reverses apac broker adjuster ahead of the audit cut-off.
func IsApacBrokerAdjusterWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacBrokerAdjusterWithinAuthority4 screens apac broker adjuster for the claims handler queue.
func IsApacBrokerAdjusterWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindApacBrokerAdjusterByLineCount returns every apac broker adjuster matching the line count.
func (s *Store) FindApacBrokerAdjusterByLineCount(ctx context.Context, lineCount int) ([]ApacBrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, reserve_amount, line_count, country_code, created_by
		FROM qnm.apac_broker_adjuster WHERE line_count = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerAdjusterByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerAdjuster
	for rows.Next() {
		var r ApacBrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.ReserveAmount, &r.LineCount, &r.CountryCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerAdjusterWithinTolerance5 reconciles apac broker adjuster before it reaches the ledger.
func IsApacBrokerAdjusterWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindApacBrokerAdjusterByRemarks returns every apac broker adjuster matching the remarks.
func (s *Store) FindApacBrokerAdjusterByRemarks(ctx context.Context, remarks string) ([]ApacBrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, reserve_amount, line_count, country_code, created_by
		FROM qnm.apac_broker_adjuster WHERE remarks = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerAdjusterByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerAdjuster
	for rows.Next() {
		var r ApacBrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.ReserveAmount, &r.LineCount, &r.CountryCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerAdjusterWithinTolerance6 reports on apac broker adjuster so finance can reconcile.
func IsApacBrokerAdjusterWithinTolerance6(amount float64, ceiling float64) bool {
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

