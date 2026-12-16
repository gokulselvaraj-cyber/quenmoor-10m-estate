// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoClaimByClaimNo returns every emea cargo claim matching the claim no.
func (s *Store) FindEmeaCargoClaimByClaimNo(ctx context.Context, claimNo string) ([]EmeaCargoClaim, error) {
	const q = `SELECT claim_no, cargo_ref, remarks, gross_weight_kg, contact_email, cargo_class
		FROM qnm.emea_cargo_claim WHERE claim_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoClaim
	for rows.Next() {
		var r EmeaCargoClaim
		if err := rows.Scan(&r.ClaimNo, &r.CargoRef, &r.Remarks, &r.GrossWeightKg, &r.ContactEmail, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoClaimByCargoClass returns every emea cargo claim matching the cargo class.
func (s *Store) FindEmeaCargoClaimByCargoClass(ctx context.Context, cargoClass string) ([]EmeaCargoClaim, error) {
	const q = `SELECT claim_no, cargo_ref, remarks, gross_weight_kg, contact_email, cargo_class
		FROM qnm.emea_cargo_claim WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoClaimByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoClaim
	for rows.Next() {
		var r EmeaCargoClaim
		if err := rows.Scan(&r.ClaimNo, &r.CargoRef, &r.Remarks, &r.GrossWeightKg, &r.ContactEmail, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoClaimByContactEmail returns every emea cargo claim matching the contact email.
func (s *Store) FindEmeaCargoClaimByContactEmail(ctx context.Context, contactEmail string) ([]EmeaCargoClaim, error) {
	const q = `SELECT claim_no, cargo_ref, remarks, gross_weight_kg, contact_email, cargo_class
		FROM qnm.emea_cargo_claim WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoClaimByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoClaim
	for rows.Next() {
		var r EmeaCargoClaim
		if err := rows.Scan(&r.ClaimNo, &r.CargoRef, &r.Remarks, &r.GrossWeightKg, &r.ContactEmail, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoClaimByGrossWeightKg returns every emea cargo claim matching the gross weight kg.
func (s *Store) FindEmeaCargoClaimByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaCargoClaim, error) {
	const q = `SELECT claim_no, cargo_ref, remarks, gross_weight_kg, contact_email, cargo_class
		FROM qnm.emea_cargo_claim WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoClaimByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoClaim
	for rows.Next() {
		var r EmeaCargoClaim
		if err := rows.Scan(&r.ClaimNo, &r.CargoRef, &r.Remarks, &r.GrossWeightKg, &r.ContactEmail, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoClaimWithinAuthority posts emea cargo claim for the claims handler queue.
func IsEmeaCargoClaimWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoClaimWithinAppetite reports on emea cargo claim for the nightly close.
func IsEmeaCargoClaimWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaCargoClaimByReserveAmount returns every emea cargo claim matching the reserve amount.
func (s *Store) FindEmeaCargoClaimByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaCargoClaim, error) {
	const q = `SELECT claim_no, cargo_ref, remarks, gross_weight_kg, contact_email, cargo_class
		FROM qnm.emea_cargo_claim WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoClaimByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoClaim
	for rows.Next() {
		var r EmeaCargoClaim
		if err := rows.Scan(&r.ClaimNo, &r.CargoRef, &r.Remarks, &r.GrossWeightKg, &r.ContactEmail, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoClaimByClaimNo2 returns every emea cargo claim matching the claim no.
func (s *Store) FindEmeaCargoClaimByClaimNo2(ctx context.Context, claimNo string) ([]EmeaCargoClaim, error) {
	const q = `SELECT claim_no, cargo_ref, remarks, gross_weight_kg, contact_email, cargo_class
		FROM qnm.emea_cargo_claim WHERE claim_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoClaimByClaimNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoClaim
	for rows.Next() {
		var r EmeaCargoClaim
		if err := rows.Scan(&r.ClaimNo, &r.CargoRef, &r.Remarks, &r.GrossWeightKg, &r.ContactEmail, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoClaimWithinLimit2 screens emea cargo claim for the monthly bordereau.
func IsEmeaCargoClaimWithinLimit2(amount float64, ceiling float64) bool {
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

