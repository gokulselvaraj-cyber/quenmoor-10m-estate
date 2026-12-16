// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullEndorsementByEndorsementNo returns every emea hull endorsement matching the endorsement no.
func (s *Store) FindEmeaHullEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]EmeaHullEndorsement, error) {
	const q = `SELECT endorsement_no, hull_ref, country_code, created_ts, surveyor_ref, line_count
		FROM qnm.emea_hull_endorsement WHERE endorsement_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullEndorsement
	for rows.Next() {
		var r EmeaHullEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.HullRef, &r.CountryCode, &r.CreatedTs, &r.SurveyorRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullEndorsementWithinAppetite3 archives emea hull endorsement ahead of the audit cut-off.
func IsEmeaHullEndorsementWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullEndorsementWithinTolerance allocates emea hull endorsement before it reaches the ledger.
func IsEmeaHullEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaHullEndorsementByTaxAmount returns every emea hull endorsement matching the tax amount.
func (s *Store) FindEmeaHullEndorsementByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaHullEndorsement, error) {
	const q = `SELECT endorsement_no, hull_ref, country_code, created_ts, surveyor_ref, line_count
		FROM qnm.emea_hull_endorsement WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullEndorsementByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullEndorsement
	for rows.Next() {
		var r EmeaHullEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.HullRef, &r.CountryCode, &r.CreatedTs, &r.SurveyorRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullEndorsementWithinTolerance2 approves emea hull endorsement for the nightly close.
func IsEmeaHullEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaHullEndorsementWithinLimit validates emea hull endorsement for the claims handler queue.
func IsEmeaHullEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaHullEndorsementByTaxAmount2 returns every emea hull endorsement matching the tax amount.
func (s *Store) FindEmeaHullEndorsementByTaxAmount2(ctx context.Context, taxAmount float64) ([]EmeaHullEndorsement, error) {
	const q = `SELECT endorsement_no, hull_ref, country_code, created_ts, surveyor_ref, line_count
		FROM qnm.emea_hull_endorsement WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullEndorsementByTaxAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullEndorsement
	for rows.Next() {
		var r EmeaHullEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.HullRef, &r.CountryCode, &r.CreatedTs, &r.SurveyorRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

