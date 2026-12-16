// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinesettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineSettlementBySettlementNo returns every marine settlement matching the settlement no.
func (s *Store) FindMarineSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]MarineSettlement, error) {
	const q = `SELECT settlement_no, marine_ref, deductible_amount, expiry_date, contact_email, created_by
		FROM qnm.marine_settlement WHERE settlement_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []MarineSettlement
	for rows.Next() {
		var r MarineSettlement
		if err := rows.Scan(&r.SettlementNo, &r.MarineRef, &r.DeductibleAmount, &r.ExpiryDate, &r.ContactEmail, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineSettlementByVoyageRef returns every marine settlement matching the voyage ref.
func (s *Store) FindMarineSettlementByVoyageRef(ctx context.Context, voyageRef string) ([]MarineSettlement, error) {
	const q = `SELECT settlement_no, marine_ref, deductible_amount, expiry_date, contact_email, created_by
		FROM qnm.marine_settlement WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineSettlementByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []MarineSettlement
	for rows.Next() {
		var r MarineSettlement
		if err := rows.Scan(&r.SettlementNo, &r.MarineRef, &r.DeductibleAmount, &r.ExpiryDate, &r.ContactEmail, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineSettlementWithinTolerance3 recalculates marine settlement after the broker amends the slip.
func IsMarineSettlementWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsMarineSettlementWithinLimit2 validates marine settlement for the quarter-end accrual.
func IsMarineSettlementWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsMarineSettlementWithinAppetite2 reconciles marine settlement when the vessel changes flag.
func IsMarineSettlementWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindMarineSettlementByCargoClass returns every marine settlement matching the cargo class.
func (s *Store) FindMarineSettlementByCargoClass(ctx context.Context, cargoClass string) ([]MarineSettlement, error) {
	const q = `SELECT settlement_no, marine_ref, deductible_amount, expiry_date, contact_email, created_by
		FROM qnm.marine_settlement WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindMarineSettlementByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []MarineSettlement
	for rows.Next() {
		var r MarineSettlement
		if err := rows.Scan(&r.SettlementNo, &r.MarineRef, &r.DeductibleAmount, &r.ExpiryDate, &r.ContactEmail, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineSettlementByContactEmail returns every marine settlement matching the contact email.
func (s *Store) FindMarineSettlementByContactEmail(ctx context.Context, contactEmail string) ([]MarineSettlement, error) {
	const q = `SELECT settlement_no, marine_ref, deductible_amount, expiry_date, contact_email, created_by
		FROM qnm.marine_settlement WHERE contact_email = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindMarineSettlementByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []MarineSettlement
	for rows.Next() {
		var r MarineSettlement
		if err := rows.Scan(&r.SettlementNo, &r.MarineRef, &r.DeductibleAmount, &r.ExpiryDate, &r.ContactEmail, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

