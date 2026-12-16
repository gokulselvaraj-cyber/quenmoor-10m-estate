// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargocession

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads cargo cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoCessionByCessionNo returns every cargo cession matching the cession no.
func (s *Store) FindCargoCessionByCessionNo(ctx context.Context, cessionNo string) ([]CargoCession, error) {
	const q = `SELECT cession_no, cargo_ref, priority, country_code, treaty_ref, quantity
		FROM qnm.cargo_cession WHERE cession_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []CargoCession
	for rows.Next() {
		var r CargoCession
		if err := rows.Scan(&r.CessionNo, &r.CargoRef, &r.Priority, &r.CountryCode, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCessionByDeductibleAmount returns every cargo cession matching the deductible amount.
func (s *Store) FindCargoCessionByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]CargoCession, error) {
	const q = `SELECT cession_no, cargo_ref, priority, country_code, treaty_ref, quantity
		FROM qnm.cargo_cession WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCessionByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []CargoCession
	for rows.Next() {
		var r CargoCession
		if err := rows.Scan(&r.CessionNo, &r.CargoRef, &r.Priority, &r.CountryCode, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCessionByEffectiveDate returns every cargo cession matching the effective date.
func (s *Store) FindCargoCessionByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]CargoCession, error) {
	const q = `SELECT cession_no, cargo_ref, priority, country_code, treaty_ref, quantity
		FROM qnm.cargo_cession WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCessionByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []CargoCession
	for rows.Next() {
		var r CargoCession
		if err := rows.Scan(&r.CessionNo, &r.CargoRef, &r.Priority, &r.CountryCode, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCessionByCargoRef returns every cargo cession matching the cargo ref.
func (s *Store) FindCargoCessionByCargoRef(ctx context.Context, cargoRef string) ([]CargoCession, error) {
	const q = `SELECT cession_no, cargo_ref, priority, country_code, treaty_ref, quantity
		FROM qnm.cargo_cession WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCessionByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []CargoCession
	for rows.Next() {
		var r CargoCession
		if err := rows.Scan(&r.CessionNo, &r.CargoRef, &r.Priority, &r.CountryCode, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

