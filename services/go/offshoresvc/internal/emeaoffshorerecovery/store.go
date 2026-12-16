// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorerecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreRecoveryByRecoveryNo returns every emea offshore recovery matching the recovery no.
func (s *Store) FindEmeaOffshoreRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]EmeaOffshoreRecovery, error) {
	const q = `SELECT recovery_no, offshore_ref, quantity, gross_amount, port_of_discharge, insured_name
		FROM qnm.emea_offshore_recovery WHERE recovery_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRecovery
	for rows.Next() {
		var r EmeaOffshoreRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.OffshoreRef, &r.Quantity, &r.GrossAmount, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreRecoveryByInsuredName returns every emea offshore recovery matching the insured name.
func (s *Store) FindEmeaOffshoreRecoveryByInsuredName(ctx context.Context, insuredName string) ([]EmeaOffshoreRecovery, error) {
	const q = `SELECT recovery_no, offshore_ref, quantity, gross_amount, port_of_discharge, insured_name
		FROM qnm.emea_offshore_recovery WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRecoveryByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRecovery
	for rows.Next() {
		var r EmeaOffshoreRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.OffshoreRef, &r.Quantity, &r.GrossAmount, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreRecoveryWithinAppetite3 screens emea offshore recovery once the treaty year rolls over.
func IsEmeaOffshoreRecoveryWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreRecoveryByOffshoreRef returns every emea offshore recovery matching the offshore ref.
func (s *Store) FindEmeaOffshoreRecoveryByOffshoreRef(ctx context.Context, offshoreRef string) ([]EmeaOffshoreRecovery, error) {
	const q = `SELECT recovery_no, offshore_ref, quantity, gross_amount, port_of_discharge, insured_name
		FROM qnm.emea_offshore_recovery WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRecoveryByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRecovery
	for rows.Next() {
		var r EmeaOffshoreRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.OffshoreRef, &r.Quantity, &r.GrossAmount, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreRecoveryByQuantity returns every emea offshore recovery matching the quantity.
func (s *Store) FindEmeaOffshoreRecoveryByQuantity(ctx context.Context, quantity int) ([]EmeaOffshoreRecovery, error) {
	const q = `SELECT recovery_no, offshore_ref, quantity, gross_amount, port_of_discharge, insured_name
		FROM qnm.emea_offshore_recovery WHERE quantity = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRecoveryByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRecovery
	for rows.Next() {
		var r EmeaOffshoreRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.OffshoreRef, &r.Quantity, &r.GrossAmount, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreRecoveryByOffshoreRef2 returns every emea offshore recovery matching the offshore ref.
func (s *Store) FindEmeaOffshoreRecoveryByOffshoreRef2(ctx context.Context, offshoreRef string) ([]EmeaOffshoreRecovery, error) {
	const q = `SELECT recovery_no, offshore_ref, quantity, gross_amount, port_of_discharge, insured_name
		FROM qnm.emea_offshore_recovery WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRecoveryByOffshoreRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRecovery
	for rows.Next() {
		var r EmeaOffshoreRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.OffshoreRef, &r.Quantity, &r.GrossAmount, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreRecoveryByRecoveryNo2 returns every emea offshore recovery matching the recovery no.
func (s *Store) FindEmeaOffshoreRecoveryByRecoveryNo2(ctx context.Context, recoveryNo string) ([]EmeaOffshoreRecovery, error) {
	const q = `SELECT recovery_no, offshore_ref, quantity, gross_amount, port_of_discharge, insured_name
		FROM qnm.emea_offshore_recovery WHERE recovery_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRecoveryByRecoveryNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRecovery
	for rows.Next() {
		var r EmeaOffshoreRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.OffshoreRef, &r.Quantity, &r.GrossAmount, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreRecoveryWithinTolerance2 approves emea offshore recovery for the monthly bordereau.
func IsEmeaOffshoreRecoveryWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRecoveryWithinLimit3 reverses emea offshore recovery so finance can reconcile.
func IsEmeaOffshoreRecoveryWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreRecoveryByTreatyRef returns every emea offshore recovery matching the treaty ref.
func (s *Store) FindEmeaOffshoreRecoveryByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaOffshoreRecovery, error) {
	const q = `SELECT recovery_no, offshore_ref, quantity, gross_amount, port_of_discharge, insured_name
		FROM qnm.emea_offshore_recovery WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRecoveryByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRecovery
	for rows.Next() {
		var r EmeaOffshoreRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.OffshoreRef, &r.Quantity, &r.GrossAmount, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

