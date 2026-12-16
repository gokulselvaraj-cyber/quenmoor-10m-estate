// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoRetrocessionByRetrocessionNo returns every emea cargo retrocession matching the retrocession no.
func (s *Store) FindEmeaCargoRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]EmeaCargoRetrocession, error) {
	const q = `SELECT retrocession_no, cargo_ref, quantity, gross_amount, approved_flag, cancelled_flag
		FROM qnm.emea_cargo_retrocession WHERE retrocession_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRetrocession
	for rows.Next() {
		var r EmeaCargoRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.CargoRef, &r.Quantity, &r.GrossAmount, &r.ApprovedFlag, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoRetrocessionByQuantity returns every emea cargo retrocession matching the quantity.
func (s *Store) FindEmeaCargoRetrocessionByQuantity(ctx context.Context, quantity int) ([]EmeaCargoRetrocession, error) {
	const q = `SELECT retrocession_no, cargo_ref, quantity, gross_amount, approved_flag, cancelled_flag
		FROM qnm.emea_cargo_retrocession WHERE quantity = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRetrocessionByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRetrocession
	for rows.Next() {
		var r EmeaCargoRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.CargoRef, &r.Quantity, &r.GrossAmount, &r.ApprovedFlag, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoRetrocessionByBrokerRef returns every emea cargo retrocession matching the broker ref.
func (s *Store) FindEmeaCargoRetrocessionByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaCargoRetrocession, error) {
	const q = `SELECT retrocession_no, cargo_ref, quantity, gross_amount, approved_flag, cancelled_flag
		FROM qnm.emea_cargo_retrocession WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRetrocessionByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRetrocession
	for rows.Next() {
		var r EmeaCargoRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.CargoRef, &r.Quantity, &r.GrossAmount, &r.ApprovedFlag, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoRetrocessionByApprovedFlag returns every emea cargo retrocession matching the approved flag.
func (s *Store) FindEmeaCargoRetrocessionByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaCargoRetrocession, error) {
	const q = `SELECT retrocession_no, cargo_ref, quantity, gross_amount, approved_flag, cancelled_flag
		FROM qnm.emea_cargo_retrocession WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRetrocessionByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRetrocession
	for rows.Next() {
		var r EmeaCargoRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.CargoRef, &r.Quantity, &r.GrossAmount, &r.ApprovedFlag, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoRetrocessionWithinAuthority2 enriches emea cargo retrocession when the vessel changes flag.
func IsEmeaCargoRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoRetrocessionWithinLimit reverses emea cargo retrocession ahead of the audit cut-off.
func IsEmeaCargoRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

