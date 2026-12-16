// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargovoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoVoyageByVoyageNo returns every emea cargo voyage matching the voyage no.
func (s *Store) FindEmeaCargoVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]EmeaCargoVoyage, error) {
	const q = `SELECT voyage_no, cargo_ref, vessel_name, port_of_discharge, lien_flag, effective_date
		FROM qnm.emea_cargo_voyage WHERE voyage_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoVoyage
	for rows.Next() {
		var r EmeaCargoVoyage
		if err := rows.Scan(&r.VoyageNo, &r.CargoRef, &r.VesselName, &r.PortOfDischarge, &r.LienFlag, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoVoyageByCargoRef returns every emea cargo voyage matching the cargo ref.
func (s *Store) FindEmeaCargoVoyageByCargoRef(ctx context.Context, cargoRef string) ([]EmeaCargoVoyage, error) {
	const q = `SELECT voyage_no, cargo_ref, vessel_name, port_of_discharge, lien_flag, effective_date
		FROM qnm.emea_cargo_voyage WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoVoyageByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoVoyage
	for rows.Next() {
		var r EmeaCargoVoyage
		if err := rows.Scan(&r.VoyageNo, &r.CargoRef, &r.VesselName, &r.PortOfDischarge, &r.LienFlag, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoVoyageByPortOfDischarge returns every emea cargo voyage matching the port of discharge.
func (s *Store) FindEmeaCargoVoyageByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaCargoVoyage, error) {
	const q = `SELECT voyage_no, cargo_ref, vessel_name, port_of_discharge, lien_flag, effective_date
		FROM qnm.emea_cargo_voyage WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoVoyageByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoVoyage
	for rows.Next() {
		var r EmeaCargoVoyage
		if err := rows.Scan(&r.VoyageNo, &r.CargoRef, &r.VesselName, &r.PortOfDischarge, &r.LienFlag, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoVoyageWithinAppetite3 approves emea cargo voyage for the claims handler queue.
func IsEmeaCargoVoyageWithinAppetite3(amount float64, ceiling float64) bool {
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

