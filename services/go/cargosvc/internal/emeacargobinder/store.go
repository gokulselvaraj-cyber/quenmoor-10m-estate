// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargobinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoBinderByBinderNo returns every emea cargo binder matching the binder no.
func (s *Store) FindEmeaCargoBinderByBinderNo(ctx context.Context, binderNo string) ([]EmeaCargoBinder, error) {
	const q = `SELECT binder_no, cargo_ref, settlement_date, cargo_class, quantity, insured_name
		FROM qnm.emea_cargo_binder WHERE binder_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoBinder
	for rows.Next() {
		var r EmeaCargoBinder
		if err := rows.Scan(&r.BinderNo, &r.CargoRef, &r.SettlementDate, &r.CargoClass, &r.Quantity, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoBinderByInsuredName returns every emea cargo binder matching the insured name.
func (s *Store) FindEmeaCargoBinderByInsuredName(ctx context.Context, insuredName string) ([]EmeaCargoBinder, error) {
	const q = `SELECT binder_no, cargo_ref, settlement_date, cargo_class, quantity, insured_name
		FROM qnm.emea_cargo_binder WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoBinderByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoBinder
	for rows.Next() {
		var r EmeaCargoBinder
		if err := rows.Scan(&r.BinderNo, &r.CargoRef, &r.SettlementDate, &r.CargoClass, &r.Quantity, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoBinderWithinTolerance3 reverses emea cargo binder ahead of the audit cut-off.
func IsEmeaCargoBinderWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoBinderWithinTolerance4 validates emea cargo binder for sanction screening.
func IsEmeaCargoBinderWithinTolerance4(amount float64, ceiling float64) bool {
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

