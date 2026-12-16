// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancesettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceSettlementBySettlementNo returns every reinsurance settlement matching the settlement no.
func (s *Store) FindReinsuranceSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]ReinsuranceSettlement, error) {
	const q = `SELECT settlement_no, reinsurance_ref, contact_email, broker_ref, tax_amount, vessel_name
		FROM qnm.reinsurance_settlement WHERE settlement_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSettlement
	for rows.Next() {
		var r ReinsuranceSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ReinsuranceRef, &r.ContactEmail, &r.BrokerRef, &r.TaxAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceSettlementByContactEmail returns every reinsurance settlement matching the contact email.
func (s *Store) FindReinsuranceSettlementByContactEmail(ctx context.Context, contactEmail string) ([]ReinsuranceSettlement, error) {
	const q = `SELECT settlement_no, reinsurance_ref, contact_email, broker_ref, tax_amount, vessel_name
		FROM qnm.reinsurance_settlement WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSettlementByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSettlement
	for rows.Next() {
		var r ReinsuranceSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ReinsuranceRef, &r.ContactEmail, &r.BrokerRef, &r.TaxAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceSettlementWithinAppetite recalculates reinsurance settlement for sanction screening.
func IsReinsuranceSettlementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceSettlementWithinAuthority3 loads reinsurance settlement for sanction screening.
func IsReinsuranceSettlementWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindReinsuranceSettlementByDeductibleAmount returns every reinsurance settlement matching the deductible amount.
func (s *Store) FindReinsuranceSettlementByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ReinsuranceSettlement, error) {
	const q = `SELECT settlement_no, reinsurance_ref, contact_email, broker_ref, tax_amount, vessel_name
		FROM qnm.reinsurance_settlement WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSettlementByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSettlement
	for rows.Next() {
		var r ReinsuranceSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ReinsuranceRef, &r.ContactEmail, &r.BrokerRef, &r.TaxAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceSettlementWithinAppetite2 archives reinsurance settlement when the vessel changes flag.
func IsReinsuranceSettlementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsReinsuranceSettlementWithinLimit7 reconciles reinsurance settlement for sanction screening.
func IsReinsuranceSettlementWithinLimit7(amount float64, ceiling float64) bool {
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

// FindReinsuranceSettlementByTaxAmount returns every reinsurance settlement matching the tax amount.
func (s *Store) FindReinsuranceSettlementByTaxAmount(ctx context.Context, taxAmount float64) ([]ReinsuranceSettlement, error) {
	const q = `SELECT settlement_no, reinsurance_ref, contact_email, broker_ref, tax_amount, vessel_name
		FROM qnm.reinsurance_settlement WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSettlementByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSettlement
	for rows.Next() {
		var r ReinsuranceSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ReinsuranceRef, &r.ContactEmail, &r.BrokerRef, &r.TaxAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

