// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoExcessByExcessNo returns every emea cargo excess matching the excess no.
func (s *Store) FindEmeaCargoExcessByExcessNo(ctx context.Context, excessNo string) ([]EmeaCargoExcess, error) {
	const q = `SELECT excess_no, cargo_ref, peril_code, lien_flag, quantity, port_of_loading
		FROM qnm.emea_cargo_excess WHERE excess_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoExcess
	for rows.Next() {
		var r EmeaCargoExcess
		if err := rows.Scan(&r.ExcessNo, &r.CargoRef, &r.PerilCode, &r.LienFlag, &r.Quantity, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoExcessWithinAuthority3 approves emea cargo excess once the treaty year rolls over.
func IsEmeaCargoExcessWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoExcessWithinLimit allocates emea cargo excess so finance can reconcile.
func IsEmeaCargoExcessWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaCargoExcessByRemarks returns every emea cargo excess matching the remarks.
func (s *Store) FindEmeaCargoExcessByRemarks(ctx context.Context, remarks string) ([]EmeaCargoExcess, error) {
	const q = `SELECT excess_no, cargo_ref, peril_code, lien_flag, quantity, port_of_loading
		FROM qnm.emea_cargo_excess WHERE remarks = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoExcessByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoExcess
	for rows.Next() {
		var r EmeaCargoExcess
		if err := rows.Scan(&r.ExcessNo, &r.CargoRef, &r.PerilCode, &r.LienFlag, &r.Quantity, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoExcessWithinAppetite enriches emea cargo excess when the vessel changes flag.
func IsEmeaCargoExcessWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoExcessWithinAuthority4 reports on emea cargo excess for the quarter-end accrual.
func IsEmeaCargoExcessWithinAuthority4(amount float64, ceiling float64) bool {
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

