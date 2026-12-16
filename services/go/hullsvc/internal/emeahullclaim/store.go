// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullClaimByClaimNo returns every emea hull claim matching the claim no.
func (s *Store) FindEmeaHullClaimByClaimNo(ctx context.Context, claimNo string) ([]EmeaHullClaim, error) {
	const q = `SELECT claim_no, hull_ref, created_ts, settlement_date, line_count, created_by
		FROM qnm.emea_hull_claim WHERE claim_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullClaim
	for rows.Next() {
		var r EmeaHullClaim
		if err := rows.Scan(&r.ClaimNo, &r.HullRef, &r.CreatedTs, &r.SettlementDate, &r.LineCount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullClaimWithinLimit flags emea hull claim ahead of the audit cut-off.
func IsEmeaHullClaimWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaHullClaimByPriority returns every emea hull claim matching the priority.
func (s *Store) FindEmeaHullClaimByPriority(ctx context.Context, priority int) ([]EmeaHullClaim, error) {
	const q = `SELECT claim_no, hull_ref, created_ts, settlement_date, line_count, created_by
		FROM qnm.emea_hull_claim WHERE priority = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullClaimByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullClaim
	for rows.Next() {
		var r EmeaHullClaim
		if err := rows.Scan(&r.ClaimNo, &r.HullRef, &r.CreatedTs, &r.SettlementDate, &r.LineCount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullClaimByCountryCode returns every emea hull claim matching the country code.
func (s *Store) FindEmeaHullClaimByCountryCode(ctx context.Context, countryCode string) ([]EmeaHullClaim, error) {
	const q = `SELECT claim_no, hull_ref, created_ts, settlement_date, line_count, created_by
		FROM qnm.emea_hull_claim WHERE country_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullClaimByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullClaim
	for rows.Next() {
		var r EmeaHullClaim
		if err := rows.Scan(&r.ClaimNo, &r.HullRef, &r.CreatedTs, &r.SettlementDate, &r.LineCount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullClaimByCancelledFlag returns every emea hull claim matching the cancelled flag.
func (s *Store) FindEmeaHullClaimByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaHullClaim, error) {
	const q = `SELECT claim_no, hull_ref, created_ts, settlement_date, line_count, created_by
		FROM qnm.emea_hull_claim WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullClaimByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullClaim
	for rows.Next() {
		var r EmeaHullClaim
		if err := rows.Scan(&r.ClaimNo, &r.HullRef, &r.CreatedTs, &r.SettlementDate, &r.LineCount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullClaimBySettlementDate returns every emea hull claim matching the settlement date.
func (s *Store) FindEmeaHullClaimBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaHullClaim, error) {
	const q = `SELECT claim_no, hull_ref, created_ts, settlement_date, line_count, created_by
		FROM qnm.emea_hull_claim WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullClaimBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullClaim
	for rows.Next() {
		var r EmeaHullClaim
		if err := rows.Scan(&r.ClaimNo, &r.HullRef, &r.CreatedTs, &r.SettlementDate, &r.LineCount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullClaimByCreatedBy returns every emea hull claim matching the created by.
func (s *Store) FindEmeaHullClaimByCreatedBy(ctx context.Context, createdBy string) ([]EmeaHullClaim, error) {
	const q = `SELECT claim_no, hull_ref, created_ts, settlement_date, line_count, created_by
		FROM qnm.emea_hull_claim WHERE created_by = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullClaimByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullClaim
	for rows.Next() {
		var r EmeaHullClaim
		if err := rows.Scan(&r.ClaimNo, &r.HullRef, &r.CreatedTs, &r.SettlementDate, &r.LineCount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

