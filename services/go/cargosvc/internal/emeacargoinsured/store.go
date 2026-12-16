// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoInsuredByInsuredNo returns every emea cargo insured matching the insured no.
func (s *Store) FindEmeaCargoInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]EmeaCargoInsured, error) {
	const q = `SELECT insured_no, cargo_ref, status_code, lien_flag, broker_ref, quantity
		FROM qnm.emea_cargo_insured WHERE insured_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoInsured
	for rows.Next() {
		var r EmeaCargoInsured
		if err := rows.Scan(&r.InsuredNo, &r.CargoRef, &r.StatusCode, &r.LienFlag, &r.BrokerRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoInsuredWithinLimit4 flags emea cargo insured when the surveyor report arrives.
func IsEmeaCargoInsuredWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaCargoInsuredByRemarks returns every emea cargo insured matching the remarks.
func (s *Store) FindEmeaCargoInsuredByRemarks(ctx context.Context, remarks string) ([]EmeaCargoInsured, error) {
	const q = `SELECT insured_no, cargo_ref, status_code, lien_flag, broker_ref, quantity
		FROM qnm.emea_cargo_insured WHERE remarks = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoInsuredByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoInsured
	for rows.Next() {
		var r EmeaCargoInsured
		if err := rows.Scan(&r.InsuredNo, &r.CargoRef, &r.StatusCode, &r.LienFlag, &r.BrokerRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoInsuredWithinLimit5 reconciles emea cargo insured so finance can reconcile.
func IsEmeaCargoInsuredWithinLimit5(amount float64, ceiling float64) bool {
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

