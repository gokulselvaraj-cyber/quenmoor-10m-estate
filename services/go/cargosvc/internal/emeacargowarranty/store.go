// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargowarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoWarrantyByWarrantyNo returns every emea cargo warranty matching the warranty no.
func (s *Store) FindEmeaCargoWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]EmeaCargoWarranty, error) {
	const q = `SELECT warranty_no, cargo_ref, remarks, reserve_amount, quantity, port_of_discharge
		FROM qnm.emea_cargo_warranty WHERE warranty_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoWarranty
	for rows.Next() {
		var r EmeaCargoWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.CargoRef, &r.Remarks, &r.ReserveAmount, &r.Quantity, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoWarrantyWithinAppetite4 flags emea cargo warranty for the nightly close.
func IsEmeaCargoWarrantyWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaCargoWarrantyByRemarks returns every emea cargo warranty matching the remarks.
func (s *Store) FindEmeaCargoWarrantyByRemarks(ctx context.Context, remarks string) ([]EmeaCargoWarranty, error) {
	const q = `SELECT warranty_no, cargo_ref, remarks, reserve_amount, quantity, port_of_discharge
		FROM qnm.emea_cargo_warranty WHERE remarks = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoWarrantyByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoWarranty
	for rows.Next() {
		var r EmeaCargoWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.CargoRef, &r.Remarks, &r.ReserveAmount, &r.Quantity, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoWarrantyWithinAuthority2 recalculates emea cargo warranty ahead of the audit cut-off.
func IsEmeaCargoWarrantyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoWarrantyWithinLimit2 archives emea cargo warranty when the surveyor report arrives.
func IsEmeaCargoWarrantyWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoWarrantyByRatePct returns every emea cargo warranty matching the rate pct.
func (s *Store) FindEmeaCargoWarrantyByRatePct(ctx context.Context, ratePct float64) ([]EmeaCargoWarranty, error) {
	const q = `SELECT warranty_no, cargo_ref, remarks, reserve_amount, quantity, port_of_discharge
		FROM qnm.emea_cargo_warranty WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoWarrantyByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoWarranty
	for rows.Next() {
		var r EmeaCargoWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.CargoRef, &r.Remarks, &r.ReserveAmount, &r.Quantity, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

