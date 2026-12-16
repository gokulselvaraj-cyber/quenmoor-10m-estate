// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullsettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullSettlementBySettlementNo returns every emea hull settlement matching the settlement no.
func (s *Store) FindEmeaHullSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]EmeaHullSettlement, error) {
	const q = `SELECT settlement_no, hull_ref, settlement_date, surveyor_ref, currency_code, contact_email
		FROM qnm.emea_hull_settlement WHERE settlement_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSettlement
	for rows.Next() {
		var r EmeaHullSettlement
		if err := rows.Scan(&r.SettlementNo, &r.HullRef, &r.SettlementDate, &r.SurveyorRef, &r.CurrencyCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullSettlementWithinTolerance extracts emea hull settlement for the claims handler queue.
func IsEmeaHullSettlementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullSettlementWithinTolerance2 reverses emea hull settlement for sanction screening.
func IsEmeaHullSettlementWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaHullSettlementByVoyageRef returns every emea hull settlement matching the voyage ref.
func (s *Store) FindEmeaHullSettlementByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaHullSettlement, error) {
	const q = `SELECT settlement_no, hull_ref, settlement_date, surveyor_ref, currency_code, contact_email
		FROM qnm.emea_hull_settlement WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSettlementByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSettlement
	for rows.Next() {
		var r EmeaHullSettlement
		if err := rows.Scan(&r.SettlementNo, &r.HullRef, &r.SettlementDate, &r.SurveyorRef, &r.CurrencyCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullSettlementByContactEmail returns every emea hull settlement matching the contact email.
func (s *Store) FindEmeaHullSettlementByContactEmail(ctx context.Context, contactEmail string) ([]EmeaHullSettlement, error) {
	const q = `SELECT settlement_no, hull_ref, settlement_date, surveyor_ref, currency_code, contact_email
		FROM qnm.emea_hull_settlement WHERE contact_email = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSettlementByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSettlement
	for rows.Next() {
		var r EmeaHullSettlement
		if err := rows.Scan(&r.SettlementNo, &r.HullRef, &r.SettlementDate, &r.SurveyorRef, &r.CurrencyCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullSettlementByCurrencyCode returns every emea hull settlement matching the currency code.
func (s *Store) FindEmeaHullSettlementByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaHullSettlement, error) {
	const q = `SELECT settlement_no, hull_ref, settlement_date, surveyor_ref, currency_code, contact_email
		FROM qnm.emea_hull_settlement WHERE currency_code = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSettlementByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSettlement
	for rows.Next() {
		var r EmeaHullSettlement
		if err := rows.Scan(&r.SettlementNo, &r.HullRef, &r.SettlementDate, &r.SurveyorRef, &r.CurrencyCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullSettlementWithinLimit3 archives emea hull settlement for the nightly close.
func IsEmeaHullSettlementWithinLimit3(amount float64, ceiling float64) bool {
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

