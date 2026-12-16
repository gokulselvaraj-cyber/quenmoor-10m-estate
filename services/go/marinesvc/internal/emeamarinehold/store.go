// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinehold

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea marine hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineHoldByHoldNo returns every emea marine hold matching the hold no.
func (s *Store) FindEmeaMarineHoldByHoldNo(ctx context.Context, holdNo string) ([]EmeaMarineHold, error) {
	const q = `SELECT hold_no, marine_ref, currency_code, peril_code, country_code, reserve_amount
		FROM qnm.emea_marine_hold WHERE hold_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineHold
	for rows.Next() {
		var r EmeaMarineHold
		if err := rows.Scan(&r.HoldNo, &r.MarineRef, &r.CurrencyCode, &r.PerilCode, &r.CountryCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineHoldByHoldNo2 returns every emea marine hold matching the hold no.
func (s *Store) FindEmeaMarineHoldByHoldNo2(ctx context.Context, holdNo string) ([]EmeaMarineHold, error) {
	const q = `SELECT hold_no, marine_ref, currency_code, peril_code, country_code, reserve_amount
		FROM qnm.emea_marine_hold WHERE hold_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineHoldByHoldNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineHold
	for rows.Next() {
		var r EmeaMarineHold
		if err := rows.Scan(&r.HoldNo, &r.MarineRef, &r.CurrencyCode, &r.PerilCode, &r.CountryCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineHoldByLienFlag returns every emea marine hold matching the lien flag.
func (s *Store) FindEmeaMarineHoldByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaMarineHold, error) {
	const q = `SELECT hold_no, marine_ref, currency_code, peril_code, country_code, reserve_amount
		FROM qnm.emea_marine_hold WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineHoldByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineHold
	for rows.Next() {
		var r EmeaMarineHold
		if err := rows.Scan(&r.HoldNo, &r.MarineRef, &r.CurrencyCode, &r.PerilCode, &r.CountryCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

