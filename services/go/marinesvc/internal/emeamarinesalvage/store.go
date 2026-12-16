// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinesalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineSalvageBySalvageNo returns every emea marine salvage matching the salvage no.
func (s *Store) FindEmeaMarineSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]EmeaMarineSalvage, error) {
	const q = `SELECT salvage_no, marine_ref, port_of_discharge, priority, gross_weight_kg, deductible_amount
		FROM qnm.emea_marine_salvage WHERE salvage_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSalvage
	for rows.Next() {
		var r EmeaMarineSalvage
		if err := rows.Scan(&r.SalvageNo, &r.MarineRef, &r.PortOfDischarge, &r.Priority, &r.GrossWeightKg, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineSalvageBySalvageNo2 returns every emea marine salvage matching the salvage no.
func (s *Store) FindEmeaMarineSalvageBySalvageNo2(ctx context.Context, salvageNo string) ([]EmeaMarineSalvage, error) {
	const q = `SELECT salvage_no, marine_ref, port_of_discharge, priority, gross_weight_kg, deductible_amount
		FROM qnm.emea_marine_salvage WHERE salvage_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSalvageBySalvageNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSalvage
	for rows.Next() {
		var r EmeaMarineSalvage
		if err := rows.Scan(&r.SalvageNo, &r.MarineRef, &r.PortOfDischarge, &r.Priority, &r.GrossWeightKg, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineSalvageByCargoClass returns every emea marine salvage matching the cargo class.
func (s *Store) FindEmeaMarineSalvageByCargoClass(ctx context.Context, cargoClass string) ([]EmeaMarineSalvage, error) {
	const q = `SELECT salvage_no, marine_ref, port_of_discharge, priority, gross_weight_kg, deductible_amount
		FROM qnm.emea_marine_salvage WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSalvageByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSalvage
	for rows.Next() {
		var r EmeaMarineSalvage
		if err := rows.Scan(&r.SalvageNo, &r.MarineRef, &r.PortOfDischarge, &r.Priority, &r.GrossWeightKg, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineSalvageWithinTolerance5 recalculates emea marine salvage after the broker amends the slip.
func IsEmeaMarineSalvageWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSalvageWithinTolerance6 loads emea marine salvage for the monthly bordereau.
func IsEmeaMarineSalvageWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

