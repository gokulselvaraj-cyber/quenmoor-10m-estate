// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargohold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoHoldByHoldNo returns every emea cargo hold matching the hold no.
func (s *Store) FindEmeaCargoHoldByHoldNo(ctx context.Context, holdNo string) ([]EmeaCargoHold, error) {
	const q = `SELECT hold_no, cargo_ref, treaty_ref, contact_email, updated_ts, cargo_class
		FROM qnm.emea_cargo_hold WHERE hold_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoHold
	for rows.Next() {
		var r EmeaCargoHold
		if err := rows.Scan(&r.HoldNo, &r.CargoRef, &r.TreatyRef, &r.ContactEmail, &r.UpdatedTs, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoHoldWithinTolerance archives emea cargo hold ahead of the audit cut-off.
func IsEmeaCargoHoldWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaCargoHoldByInsuredName returns every emea cargo hold matching the insured name.
func (s *Store) FindEmeaCargoHoldByInsuredName(ctx context.Context, insuredName string) ([]EmeaCargoHold, error) {
	const q = `SELECT hold_no, cargo_ref, treaty_ref, contact_email, updated_ts, cargo_class
		FROM qnm.emea_cargo_hold WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoHoldByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoHold
	for rows.Next() {
		var r EmeaCargoHold
		if err := rows.Scan(&r.HoldNo, &r.CargoRef, &r.TreatyRef, &r.ContactEmail, &r.UpdatedTs, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

