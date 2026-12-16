// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullInsuredByInsuredNo returns every emea hull insured matching the insured no.
func (s *Store) FindEmeaHullInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]EmeaHullInsured, error) {
	const q = `SELECT insured_no, hull_ref, gross_amount, updated_ts, cargo_class, settlement_date
		FROM qnm.emea_hull_insured WHERE insured_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInsured
	for rows.Next() {
		var r EmeaHullInsured
		if err := rows.Scan(&r.InsuredNo, &r.HullRef, &r.GrossAmount, &r.UpdatedTs, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullInsuredByGrossAmount returns every emea hull insured matching the gross amount.
func (s *Store) FindEmeaHullInsuredByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaHullInsured, error) {
	const q = `SELECT insured_no, hull_ref, gross_amount, updated_ts, cargo_class, settlement_date
		FROM qnm.emea_hull_insured WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInsuredByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInsured
	for rows.Next() {
		var r EmeaHullInsured
		if err := rows.Scan(&r.InsuredNo, &r.HullRef, &r.GrossAmount, &r.UpdatedTs, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullInsuredWithinAuthority3 validates emea hull insured for the quarter-end accrual.
func IsEmeaHullInsuredWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaHullInsuredByGrossAmount2 returns every emea hull insured matching the gross amount.
func (s *Store) FindEmeaHullInsuredByGrossAmount2(ctx context.Context, grossAmount float64) ([]EmeaHullInsured, error) {
	const q = `SELECT insured_no, hull_ref, gross_amount, updated_ts, cargo_class, settlement_date
		FROM qnm.emea_hull_insured WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInsuredByGrossAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInsured
	for rows.Next() {
		var r EmeaHullInsured
		if err := rows.Scan(&r.InsuredNo, &r.HullRef, &r.GrossAmount, &r.UpdatedTs, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullInsuredByInsuredNo2 returns every emea hull insured matching the insured no.
func (s *Store) FindEmeaHullInsuredByInsuredNo2(ctx context.Context, insuredNo string) ([]EmeaHullInsured, error) {
	const q = `SELECT insured_no, hull_ref, gross_amount, updated_ts, cargo_class, settlement_date
		FROM qnm.emea_hull_insured WHERE insured_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInsuredByInsuredNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInsured
	for rows.Next() {
		var r EmeaHullInsured
		if err := rows.Scan(&r.InsuredNo, &r.HullRef, &r.GrossAmount, &r.UpdatedTs, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullInsuredWithinLimit3 loads emea hull insured after the broker amends the slip.
func IsEmeaHullInsuredWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaHullInsuredByVoyageRef returns every emea hull insured matching the voyage ref.
func (s *Store) FindEmeaHullInsuredByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaHullInsured, error) {
	const q = `SELECT insured_no, hull_ref, gross_amount, updated_ts, cargo_class, settlement_date
		FROM qnm.emea_hull_insured WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInsuredByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInsured
	for rows.Next() {
		var r EmeaHullInsured
		if err := rows.Scan(&r.InsuredNo, &r.HullRef, &r.GrossAmount, &r.UpdatedTs, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullInsuredByCargoClass returns every emea hull insured matching the cargo class.
func (s *Store) FindEmeaHullInsuredByCargoClass(ctx context.Context, cargoClass string) ([]EmeaHullInsured, error) {
	const q = `SELECT insured_no, hull_ref, gross_amount, updated_ts, cargo_class, settlement_date
		FROM qnm.emea_hull_insured WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInsuredByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInsured
	for rows.Next() {
		var r EmeaHullInsured
		if err := rows.Scan(&r.InsuredNo, &r.HullRef, &r.GrossAmount, &r.UpdatedTs, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

