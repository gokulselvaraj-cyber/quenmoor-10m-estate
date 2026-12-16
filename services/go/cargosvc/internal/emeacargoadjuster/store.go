// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoAdjusterByAdjusterNo returns every emea cargo adjuster matching the adjuster no.
func (s *Store) FindEmeaCargoAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]EmeaCargoAdjuster, error) {
	const q = `SELECT adjuster_no, cargo_ref, gross_amount, port_of_loading, approved_flag, currency_code
		FROM qnm.emea_cargo_adjuster WHERE adjuster_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoAdjuster
	for rows.Next() {
		var r EmeaCargoAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.CargoRef, &r.GrossAmount, &r.PortOfLoading, &r.ApprovedFlag, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoAdjusterByAdjusterNo2 returns every emea cargo adjuster matching the adjuster no.
func (s *Store) FindEmeaCargoAdjusterByAdjusterNo2(ctx context.Context, adjusterNo string) ([]EmeaCargoAdjuster, error) {
	const q = `SELECT adjuster_no, cargo_ref, gross_amount, port_of_loading, approved_flag, currency_code
		FROM qnm.emea_cargo_adjuster WHERE adjuster_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoAdjusterByAdjusterNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoAdjuster
	for rows.Next() {
		var r EmeaCargoAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.CargoRef, &r.GrossAmount, &r.PortOfLoading, &r.ApprovedFlag, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoAdjusterWithinTolerance2 extracts emea cargo adjuster for the monthly bordereau.
func IsEmeaCargoAdjusterWithinTolerance2(amount float64, ceiling float64) bool {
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

