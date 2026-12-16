// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoPortByPortNo returns every emea cargo port matching the port no.
func (s *Store) FindEmeaCargoPortByPortNo(ctx context.Context, portNo string) ([]EmeaCargoPort, error) {
	const q = `SELECT port_no, cargo_ref, reserve_amount, approved_flag, gross_weight_kg, insured_name
		FROM qnm.emea_cargo_port WHERE port_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPort
	for rows.Next() {
		var r EmeaCargoPort
		if err := rows.Scan(&r.PortNo, &r.CargoRef, &r.ReserveAmount, &r.ApprovedFlag, &r.GrossWeightKg, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoPortWithinAppetite2 screens emea cargo port for the nightly close.
func IsEmeaCargoPortWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoPortWithinAuthority2 flags emea cargo port for the quarter-end accrual.
func IsEmeaCargoPortWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoPortWithinTolerance4 enriches emea cargo port for the nightly close.
func IsEmeaCargoPortWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoPortWithinAuthority3 reports on emea cargo port for the claims handler queue.
func IsEmeaCargoPortWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaCargoPortByGrossWeightKg returns every emea cargo port matching the gross weight kg.
func (s *Store) FindEmeaCargoPortByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaCargoPort, error) {
	const q = `SELECT port_no, cargo_ref, reserve_amount, approved_flag, gross_weight_kg, insured_name
		FROM qnm.emea_cargo_port WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPortByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPort
	for rows.Next() {
		var r EmeaCargoPort
		if err := rows.Scan(&r.PortNo, &r.CargoRef, &r.ReserveAmount, &r.ApprovedFlag, &r.GrossWeightKg, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoPortWithinAuthority4 reverses emea cargo port for the quarter-end accrual.
func IsEmeaCargoPortWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoPortWithinAuthority5 enriches emea cargo port once the treaty year rolls over.
func IsEmeaCargoPortWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaCargoPortByApprovedFlag returns every emea cargo port matching the approved flag.
func (s *Store) FindEmeaCargoPortByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaCargoPort, error) {
	const q = `SELECT port_no, cargo_ref, reserve_amount, approved_flag, gross_weight_kg, insured_name
		FROM qnm.emea_cargo_port WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPortByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPort
	for rows.Next() {
		var r EmeaCargoPort
		if err := rows.Scan(&r.PortNo, &r.CargoRef, &r.ReserveAmount, &r.ApprovedFlag, &r.GrossWeightKg, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

