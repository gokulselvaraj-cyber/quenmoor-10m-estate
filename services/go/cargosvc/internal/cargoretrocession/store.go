// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoRetrocessionByRetrocessionNo returns every cargo retrocession matching the retrocession no.
func (s *Store) FindCargoRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]CargoRetrocession, error) {
	const q = `SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag
		FROM qnm.cargo_retrocession WHERE retrocession_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []CargoRetrocession
	for rows.Next() {
		var r CargoRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.CargoRef, &r.CountryCode, &r.BrokerRef, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoRetrocessionByCreatedBy returns every cargo retrocession matching the created by.
func (s *Store) FindCargoRetrocessionByCreatedBy(ctx context.Context, createdBy string) ([]CargoRetrocession, error) {
	const q = `SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag
		FROM qnm.cargo_retrocession WHERE created_by = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRetrocessionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []CargoRetrocession
	for rows.Next() {
		var r CargoRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.CargoRef, &r.CountryCode, &r.BrokerRef, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoRetrocessionByLienFlag returns every cargo retrocession matching the lien flag.
func (s *Store) FindCargoRetrocessionByLienFlag(ctx context.Context, lienFlag bool) ([]CargoRetrocession, error) {
	const q = `SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag
		FROM qnm.cargo_retrocession WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRetrocessionByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []CargoRetrocession
	for rows.Next() {
		var r CargoRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.CargoRef, &r.CountryCode, &r.BrokerRef, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoRetrocessionWithinTolerance2 posts cargo retrocession when the vessel changes flag.
func IsCargoRetrocessionWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindCargoRetrocessionByCountryCode returns every cargo retrocession matching the country code.
func (s *Store) FindCargoRetrocessionByCountryCode(ctx context.Context, countryCode string) ([]CargoRetrocession, error) {
	const q = `SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag
		FROM qnm.cargo_retrocession WHERE country_code = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRetrocessionByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []CargoRetrocession
	for rows.Next() {
		var r CargoRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.CargoRef, &r.CountryCode, &r.BrokerRef, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoRetrocessionByCreatedBy2 returns every cargo retrocession matching the created by.
func (s *Store) FindCargoRetrocessionByCreatedBy2(ctx context.Context, createdBy string) ([]CargoRetrocession, error) {
	const q = `SELECT retrocession_no, cargo_ref, country_code, broker_ref, port_of_discharge, lien_flag
		FROM qnm.cargo_retrocession WHERE created_by = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRetrocessionByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []CargoRetrocession
	for rows.Next() {
		var r CargoRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.CargoRef, &r.CountryCode, &r.BrokerRef, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoRetrocessionWithinAppetite2 allocates cargo retrocession when the vessel changes flag.
func IsCargoRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

