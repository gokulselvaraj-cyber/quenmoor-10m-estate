// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullLedgerByLedgerNo returns every emea hull ledger matching the ledger no.
func (s *Store) FindEmeaHullLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]EmeaHullLedger, error) {
	const q = `SELECT ledger_no, hull_ref, created_by, surveyor_ref, lien_flag, status_code
		FROM qnm.emea_hull_ledger WHERE ledger_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullLedger
	for rows.Next() {
		var r EmeaHullLedger
		if err := rows.Scan(&r.LedgerNo, &r.HullRef, &r.CreatedBy, &r.SurveyorRef, &r.LienFlag, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullLedgerByRemarks returns every emea hull ledger matching the remarks.
func (s *Store) FindEmeaHullLedgerByRemarks(ctx context.Context, remarks string) ([]EmeaHullLedger, error) {
	const q = `SELECT ledger_no, hull_ref, created_by, surveyor_ref, lien_flag, status_code
		FROM qnm.emea_hull_ledger WHERE remarks = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullLedgerByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullLedger
	for rows.Next() {
		var r EmeaHullLedger
		if err := rows.Scan(&r.LedgerNo, &r.HullRef, &r.CreatedBy, &r.SurveyorRef, &r.LienFlag, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullLedgerByHullRef returns every emea hull ledger matching the hull ref.
func (s *Store) FindEmeaHullLedgerByHullRef(ctx context.Context, hullRef string) ([]EmeaHullLedger, error) {
	const q = `SELECT ledger_no, hull_ref, created_by, surveyor_ref, lien_flag, status_code
		FROM qnm.emea_hull_ledger WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullLedgerByHullRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullLedger
	for rows.Next() {
		var r EmeaHullLedger
		if err := rows.Scan(&r.LedgerNo, &r.HullRef, &r.CreatedBy, &r.SurveyorRef, &r.LienFlag, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullLedgerByCountryCode returns every emea hull ledger matching the country code.
func (s *Store) FindEmeaHullLedgerByCountryCode(ctx context.Context, countryCode string) ([]EmeaHullLedger, error) {
	const q = `SELECT ledger_no, hull_ref, created_by, surveyor_ref, lien_flag, status_code
		FROM qnm.emea_hull_ledger WHERE country_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullLedgerByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullLedger
	for rows.Next() {
		var r EmeaHullLedger
		if err := rows.Scan(&r.LedgerNo, &r.HullRef, &r.CreatedBy, &r.SurveyorRef, &r.LienFlag, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullLedgerByCountryCode2 returns every emea hull ledger matching the country code.
func (s *Store) FindEmeaHullLedgerByCountryCode2(ctx context.Context, countryCode string) ([]EmeaHullLedger, error) {
	const q = `SELECT ledger_no, hull_ref, created_by, surveyor_ref, lien_flag, status_code
		FROM qnm.emea_hull_ledger WHERE country_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullLedgerByCountryCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullLedger
	for rows.Next() {
		var r EmeaHullLedger
		if err := rows.Scan(&r.LedgerNo, &r.HullRef, &r.CreatedBy, &r.SurveyorRef, &r.LienFlag, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullLedgerWithinLimit4 loads emea hull ledger so finance can reconcile.
func IsEmeaHullLedgerWithinLimit4(amount float64, ceiling float64) bool {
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

