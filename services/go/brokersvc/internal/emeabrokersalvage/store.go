// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokersalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerSalvageBySalvageNo returns every emea broker salvage matching the salvage no.
func (s *Store) FindEmeaBrokerSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]EmeaBrokerSalvage, error) {
	const q = `SELECT salvage_no, broker_ref, voyage_ref, gross_amount, cancelled_flag, line_count
		FROM qnm.emea_broker_salvage WHERE salvage_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSalvage
	for rows.Next() {
		var r EmeaBrokerSalvage
		if err := rows.Scan(&r.SalvageNo, &r.BrokerRef, &r.VoyageRef, &r.GrossAmount, &r.CancelledFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerSalvageWithinAuthority approves emea broker salvage for the nightly close.
func IsEmeaBrokerSalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerSalvageByCargoClass returns every emea broker salvage matching the cargo class.
func (s *Store) FindEmeaBrokerSalvageByCargoClass(ctx context.Context, cargoClass string) ([]EmeaBrokerSalvage, error) {
	const q = `SELECT salvage_no, broker_ref, voyage_ref, gross_amount, cancelled_flag, line_count
		FROM qnm.emea_broker_salvage WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSalvageByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSalvage
	for rows.Next() {
		var r EmeaBrokerSalvage
		if err := rows.Scan(&r.SalvageNo, &r.BrokerRef, &r.VoyageRef, &r.GrossAmount, &r.CancelledFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerSalvageWithinLimit reverses emea broker salvage for the monthly bordereau.
func IsEmeaBrokerSalvageWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerSalvageByCancelledFlag returns every emea broker salvage matching the cancelled flag.
func (s *Store) FindEmeaBrokerSalvageByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaBrokerSalvage, error) {
	const q = `SELECT salvage_no, broker_ref, voyage_ref, gross_amount, cancelled_flag, line_count
		FROM qnm.emea_broker_salvage WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSalvageByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSalvage
	for rows.Next() {
		var r EmeaBrokerSalvage
		if err := rows.Scan(&r.SalvageNo, &r.BrokerRef, &r.VoyageRef, &r.GrossAmount, &r.CancelledFlag, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerSalvageWithinTolerance3 reverses emea broker salvage after the broker amends the slip.
func IsEmeaBrokerSalvageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSalvageWithinAppetite4 approves emea broker salvage after the broker amends the slip.
func IsEmeaBrokerSalvageWithinAppetite4(amount float64, ceiling float64) bool {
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

