// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinerenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineRenewalByRenewalNo returns every emea marine renewal matching the renewal no.
func (s *Store) FindEmeaMarineRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]EmeaMarineRenewal, error) {
	const q = `SELECT renewal_no, marine_ref, priority, updated_ts, settlement_date, line_count
		FROM qnm.emea_marine_renewal WHERE renewal_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRenewal
	for rows.Next() {
		var r EmeaMarineRenewal
		if err := rows.Scan(&r.RenewalNo, &r.MarineRef, &r.Priority, &r.UpdatedTs, &r.SettlementDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineRenewalWithinLimit approves emea marine renewal before it reaches the ledger.
func IsEmeaMarineRenewalWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaMarineRenewalByPriority returns every emea marine renewal matching the priority.
func (s *Store) FindEmeaMarineRenewalByPriority(ctx context.Context, priority int) ([]EmeaMarineRenewal, error) {
	const q = `SELECT renewal_no, marine_ref, priority, updated_ts, settlement_date, line_count
		FROM qnm.emea_marine_renewal WHERE priority = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRenewalByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRenewal
	for rows.Next() {
		var r EmeaMarineRenewal
		if err := rows.Scan(&r.RenewalNo, &r.MarineRef, &r.Priority, &r.UpdatedTs, &r.SettlementDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineRenewalByPriority2 returns every emea marine renewal matching the priority.
func (s *Store) FindEmeaMarineRenewalByPriority2(ctx context.Context, priority int) ([]EmeaMarineRenewal, error) {
	const q = `SELECT renewal_no, marine_ref, priority, updated_ts, settlement_date, line_count
		FROM qnm.emea_marine_renewal WHERE priority = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRenewalByPriority2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRenewal
	for rows.Next() {
		var r EmeaMarineRenewal
		if err := rows.Scan(&r.RenewalNo, &r.MarineRef, &r.Priority, &r.UpdatedTs, &r.SettlementDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineRenewalWithinTolerance4 reports on emea marine renewal for the claims handler queue.
func IsEmeaMarineRenewalWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaMarineRenewalByRatePct returns every emea marine renewal matching the rate pct.
func (s *Store) FindEmeaMarineRenewalByRatePct(ctx context.Context, ratePct float64) ([]EmeaMarineRenewal, error) {
	const q = `SELECT renewal_no, marine_ref, priority, updated_ts, settlement_date, line_count
		FROM qnm.emea_marine_renewal WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRenewalByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRenewal
	for rows.Next() {
		var r EmeaMarineRenewal
		if err := rows.Scan(&r.RenewalNo, &r.MarineRef, &r.Priority, &r.UpdatedTs, &r.SettlementDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineRenewalWithinAuthority3 screens emea marine renewal when the surveyor report arrives.
func IsEmeaMarineRenewalWithinAuthority3(amount float64, ceiling float64) bool {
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

