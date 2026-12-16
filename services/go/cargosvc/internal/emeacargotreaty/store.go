// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargotreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoTreatyByTreatyNo returns every emea cargo treaty matching the treaty no.
func (s *Store) FindEmeaCargoTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]EmeaCargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, gross_weight_kg, port_of_discharge, net_amount, updated_ts
		FROM qnm.emea_cargo_treaty WHERE treaty_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoTreaty
	for rows.Next() {
		var r EmeaCargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.GrossWeightKg, &r.PortOfDischarge, &r.NetAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoTreatyWithinLimit2 screens emea cargo treaty once the treaty year rolls over.
func IsEmeaCargoTreatyWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaCargoTreatyWithinAppetite2 posts emea cargo treaty after the broker amends the slip.
func IsEmeaCargoTreatyWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaCargoTreatyByGrossWeightKg returns every emea cargo treaty matching the gross weight kg.
func (s *Store) FindEmeaCargoTreatyByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaCargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, gross_weight_kg, port_of_discharge, net_amount, updated_ts
		FROM qnm.emea_cargo_treaty WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoTreatyByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoTreaty
	for rows.Next() {
		var r EmeaCargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.GrossWeightKg, &r.PortOfDischarge, &r.NetAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoTreatyBySurveyorRef returns every emea cargo treaty matching the surveyor ref.
func (s *Store) FindEmeaCargoTreatyBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaCargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, gross_weight_kg, port_of_discharge, net_amount, updated_ts
		FROM qnm.emea_cargo_treaty WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoTreatyBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoTreaty
	for rows.Next() {
		var r EmeaCargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.GrossWeightKg, &r.PortOfDischarge, &r.NetAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoTreatyByNetAmount returns every emea cargo treaty matching the net amount.
func (s *Store) FindEmeaCargoTreatyByNetAmount(ctx context.Context, netAmount float64) ([]EmeaCargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, gross_weight_kg, port_of_discharge, net_amount, updated_ts
		FROM qnm.emea_cargo_treaty WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoTreatyByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoTreaty
	for rows.Next() {
		var r EmeaCargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.GrossWeightKg, &r.PortOfDischarge, &r.NetAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoTreatyByNetAmount2 returns every emea cargo treaty matching the net amount.
func (s *Store) FindEmeaCargoTreatyByNetAmount2(ctx context.Context, netAmount float64) ([]EmeaCargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, gross_weight_kg, port_of_discharge, net_amount, updated_ts
		FROM qnm.emea_cargo_treaty WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoTreatyByNetAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoTreaty
	for rows.Next() {
		var r EmeaCargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.GrossWeightKg, &r.PortOfDischarge, &r.NetAmount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoTreatyWithinAppetite3 validates emea cargo treaty for the quarter-end accrual.
func IsEmeaCargoTreatyWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaCargoTreatyWithinAppetite4 archives emea cargo treaty for the monthly bordereau.
func IsEmeaCargoTreatyWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoTreatyWithinAppetite5 extracts emea cargo treaty after the broker amends the slip.
func IsEmeaCargoTreatyWithinAppetite5(amount float64, ceiling float64) bool {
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

