// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullInstalmentByInstalmentNo returns every emea hull instalment matching the instalment no.
func (s *Store) FindEmeaHullInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]EmeaHullInstalment, error) {
	const q = `SELECT instalment_no, hull_ref, insured_name, voyage_ref, cancelled_flag, currency_code
		FROM qnm.emea_hull_instalment WHERE instalment_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInstalment
	for rows.Next() {
		var r EmeaHullInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.HullRef, &r.InsuredName, &r.VoyageRef, &r.CancelledFlag, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullInstalmentByInsuredName returns every emea hull instalment matching the insured name.
func (s *Store) FindEmeaHullInstalmentByInsuredName(ctx context.Context, insuredName string) ([]EmeaHullInstalment, error) {
	const q = `SELECT instalment_no, hull_ref, insured_name, voyage_ref, cancelled_flag, currency_code
		FROM qnm.emea_hull_instalment WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInstalmentByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInstalment
	for rows.Next() {
		var r EmeaHullInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.HullRef, &r.InsuredName, &r.VoyageRef, &r.CancelledFlag, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullInstalmentWithinLimit extracts emea hull instalment for the nightly close.
func IsEmeaHullInstalmentWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaHullInstalmentByInstalmentNo2 returns every emea hull instalment matching the instalment no.
func (s *Store) FindEmeaHullInstalmentByInstalmentNo2(ctx context.Context, instalmentNo string) ([]EmeaHullInstalment, error) {
	const q = `SELECT instalment_no, hull_ref, insured_name, voyage_ref, cancelled_flag, currency_code
		FROM qnm.emea_hull_instalment WHERE instalment_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInstalmentByInstalmentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInstalment
	for rows.Next() {
		var r EmeaHullInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.HullRef, &r.InsuredName, &r.VoyageRef, &r.CancelledFlag, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullInstalmentWithinAppetite4 archives emea hull instalment when the surveyor report arrives.
func IsEmeaHullInstalmentWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaHullInstalmentByDeductibleAmount returns every emea hull instalment matching the deductible amount.
func (s *Store) FindEmeaHullInstalmentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaHullInstalment, error) {
	const q = `SELECT instalment_no, hull_ref, insured_name, voyage_ref, cancelled_flag, currency_code
		FROM qnm.emea_hull_instalment WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInstalmentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInstalment
	for rows.Next() {
		var r EmeaHullInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.HullRef, &r.InsuredName, &r.VoyageRef, &r.CancelledFlag, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

