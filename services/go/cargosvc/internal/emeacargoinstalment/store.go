// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoInstalmentByInstalmentNo returns every emea cargo instalment matching the instalment no.
func (s *Store) FindEmeaCargoInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]EmeaCargoInstalment, error) {
	const q = `SELECT instalment_no, cargo_ref, lien_flag, treaty_ref, net_amount, gross_weight_kg
		FROM qnm.emea_cargo_instalment WHERE instalment_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoInstalment
	for rows.Next() {
		var r EmeaCargoInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.CargoRef, &r.LienFlag, &r.TreatyRef, &r.NetAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoInstalmentByApprovedFlag returns every emea cargo instalment matching the approved flag.
func (s *Store) FindEmeaCargoInstalmentByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaCargoInstalment, error) {
	const q = `SELECT instalment_no, cargo_ref, lien_flag, treaty_ref, net_amount, gross_weight_kg
		FROM qnm.emea_cargo_instalment WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoInstalmentByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoInstalment
	for rows.Next() {
		var r EmeaCargoInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.CargoRef, &r.LienFlag, &r.TreatyRef, &r.NetAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoInstalmentWithinAuthority2 approves emea cargo instalment for the claims handler queue.
func IsEmeaCargoInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInstalmentWithinAppetite3 re-rates emea cargo instalment ahead of the audit cut-off.
func IsEmeaCargoInstalmentWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaCargoInstalmentByInstalmentNo2 returns every emea cargo instalment matching the instalment no.
func (s *Store) FindEmeaCargoInstalmentByInstalmentNo2(ctx context.Context, instalmentNo string) ([]EmeaCargoInstalment, error) {
	const q = `SELECT instalment_no, cargo_ref, lien_flag, treaty_ref, net_amount, gross_weight_kg
		FROM qnm.emea_cargo_instalment WHERE instalment_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoInstalmentByInstalmentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoInstalment
	for rows.Next() {
		var r EmeaCargoInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.CargoRef, &r.LienFlag, &r.TreatyRef, &r.NetAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoInstalmentWithinAuthority3 approves emea cargo instalment after the broker amends the slip.
func IsEmeaCargoInstalmentWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaCargoInstalmentByGrossWeightKg returns every emea cargo instalment matching the gross weight kg.
func (s *Store) FindEmeaCargoInstalmentByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaCargoInstalment, error) {
	const q = `SELECT instalment_no, cargo_ref, lien_flag, treaty_ref, net_amount, gross_weight_kg
		FROM qnm.emea_cargo_instalment WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoInstalmentByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoInstalment
	for rows.Next() {
		var r EmeaCargoInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.CargoRef, &r.LienFlag, &r.TreatyRef, &r.NetAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoInstalmentByPriority returns every emea cargo instalment matching the priority.
func (s *Store) FindEmeaCargoInstalmentByPriority(ctx context.Context, priority int) ([]EmeaCargoInstalment, error) {
	const q = `SELECT instalment_no, cargo_ref, lien_flag, treaty_ref, net_amount, gross_weight_kg
		FROM qnm.emea_cargo_instalment WHERE priority = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoInstalmentByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoInstalment
	for rows.Next() {
		var r EmeaCargoInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.CargoRef, &r.LienFlag, &r.TreatyRef, &r.NetAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoInstalmentWithinAppetite4 extracts emea cargo instalment for the monthly bordereau.
func IsEmeaCargoInstalmentWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaCargoInstalmentByLineCount returns every emea cargo instalment matching the line count.
func (s *Store) FindEmeaCargoInstalmentByLineCount(ctx context.Context, lineCount int) ([]EmeaCargoInstalment, error) {
	const q = `SELECT instalment_no, cargo_ref, lien_flag, treaty_ref, net_amount, gross_weight_kg
		FROM qnm.emea_cargo_instalment WHERE line_count = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoInstalmentByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoInstalment
	for rows.Next() {
		var r EmeaCargoInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.CargoRef, &r.LienFlag, &r.TreatyRef, &r.NetAmount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

