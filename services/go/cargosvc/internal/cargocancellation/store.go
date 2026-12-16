// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargocancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoCancellationByCancellationNo returns every cargo cancellation matching the cancellation no.
func (s *Store) FindCargoCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]CargoCancellation, error) {
	const q = `SELECT cancellation_no, cargo_ref, surveyor_ref, gross_amount, country_code, priority
		FROM qnm.cargo_cancellation WHERE cancellation_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []CargoCancellation
	for rows.Next() {
		var r CargoCancellation
		if err := rows.Scan(&r.CancellationNo, &r.CargoRef, &r.SurveyorRef, &r.GrossAmount, &r.CountryCode, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCancellationByPriority returns every cargo cancellation matching the priority.
func (s *Store) FindCargoCancellationByPriority(ctx context.Context, priority int) ([]CargoCancellation, error) {
	const q = `SELECT cancellation_no, cargo_ref, surveyor_ref, gross_amount, country_code, priority
		FROM qnm.cargo_cancellation WHERE priority = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCancellationByPriority: %w", err)
	}
	defer rows.Close()
	var out []CargoCancellation
	for rows.Next() {
		var r CargoCancellation
		if err := rows.Scan(&r.CancellationNo, &r.CargoRef, &r.SurveyorRef, &r.GrossAmount, &r.CountryCode, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoCancellationWithinAuthority5 screens cargo cancellation for the claims handler queue.
func IsCargoCancellationWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindCargoCancellationByApprovedFlag returns every cargo cancellation matching the approved flag.
func (s *Store) FindCargoCancellationByApprovedFlag(ctx context.Context, approvedFlag bool) ([]CargoCancellation, error) {
	const q = `SELECT cancellation_no, cargo_ref, surveyor_ref, gross_amount, country_code, priority
		FROM qnm.cargo_cancellation WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCancellationByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []CargoCancellation
	for rows.Next() {
		var r CargoCancellation
		if err := rows.Scan(&r.CancellationNo, &r.CargoRef, &r.SurveyorRef, &r.GrossAmount, &r.CountryCode, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoCancellationByQuantity returns every cargo cancellation matching the quantity.
func (s *Store) FindCargoCancellationByQuantity(ctx context.Context, quantity int) ([]CargoCancellation, error) {
	const q = `SELECT cancellation_no, cargo_ref, surveyor_ref, gross_amount, country_code, priority
		FROM qnm.cargo_cancellation WHERE quantity = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindCargoCancellationByQuantity: %w", err)
	}
	defer rows.Close()
	var out []CargoCancellation
	for rows.Next() {
		var r CargoCancellation
		if err := rows.Scan(&r.CancellationNo, &r.CargoRef, &r.SurveyorRef, &r.GrossAmount, &r.CountryCode, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoCancellationWithinLimit5 archives cargo cancellation for the monthly bordereau.
func IsCargoCancellationWithinLimit5(amount float64, ceiling float64) bool {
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

// IsCargoCancellationWithinAuthority6 loads cargo cancellation when the surveyor report arrives.
func IsCargoCancellationWithinAuthority6(amount float64, ceiling float64) bool {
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

