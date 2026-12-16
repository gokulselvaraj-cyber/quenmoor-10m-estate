// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargosalvage

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads cargo salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoSalvageBySalvageNo returns every cargo salvage matching the salvage no.
func (s *Store) FindCargoSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]CargoSalvage, error) {
	const q = `SELECT salvage_no, cargo_ref, country_code, reserve_amount, net_amount, created_by
		FROM qnm.cargo_salvage WHERE salvage_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []CargoSalvage
	for rows.Next() {
		var r CargoSalvage
		if err := rows.Scan(&r.SalvageNo, &r.CargoRef, &r.CountryCode, &r.ReserveAmount, &r.NetAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoSalvageByCountryCode returns every cargo salvage matching the country code.
func (s *Store) FindCargoSalvageByCountryCode(ctx context.Context, countryCode string) ([]CargoSalvage, error) {
	const q = `SELECT salvage_no, cargo_ref, country_code, reserve_amount, net_amount, created_by
		FROM qnm.cargo_salvage WHERE country_code = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindCargoSalvageByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []CargoSalvage
	for rows.Next() {
		var r CargoSalvage
		if err := rows.Scan(&r.SalvageNo, &r.CargoRef, &r.CountryCode, &r.ReserveAmount, &r.NetAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoSalvageByPriority returns every cargo salvage matching the priority.
func (s *Store) FindCargoSalvageByPriority(ctx context.Context, priority int) ([]CargoSalvage, error) {
	const q = `SELECT salvage_no, cargo_ref, country_code, reserve_amount, net_amount, created_by
		FROM qnm.cargo_salvage WHERE priority = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindCargoSalvageByPriority: %w", err)
	}
	defer rows.Close()
	var out []CargoSalvage
	for rows.Next() {
		var r CargoSalvage
		if err := rows.Scan(&r.SalvageNo, &r.CargoRef, &r.CountryCode, &r.ReserveAmount, &r.NetAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

