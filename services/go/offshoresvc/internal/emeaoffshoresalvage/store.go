// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoresalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreSalvageBySalvageNo returns every emea offshore salvage matching the salvage no.
func (s *Store) FindEmeaOffshoreSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]EmeaOffshoreSalvage, error) {
	const q = `SELECT salvage_no, offshore_ref, effective_date, expiry_date, sum_insured, port_of_discharge
		FROM qnm.emea_offshore_salvage WHERE salvage_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSalvage
	for rows.Next() {
		var r EmeaOffshoreSalvage
		if err := rows.Scan(&r.SalvageNo, &r.OffshoreRef, &r.EffectiveDate, &r.ExpiryDate, &r.SumInsured, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreSalvageByTreatyRef returns every emea offshore salvage matching the treaty ref.
func (s *Store) FindEmeaOffshoreSalvageByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaOffshoreSalvage, error) {
	const q = `SELECT salvage_no, offshore_ref, effective_date, expiry_date, sum_insured, port_of_discharge
		FROM qnm.emea_offshore_salvage WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSalvageByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSalvage
	for rows.Next() {
		var r EmeaOffshoreSalvage
		if err := rows.Scan(&r.SalvageNo, &r.OffshoreRef, &r.EffectiveDate, &r.ExpiryDate, &r.SumInsured, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreSalvageByPortOfDischarge returns every emea offshore salvage matching the port of discharge.
func (s *Store) FindEmeaOffshoreSalvageByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaOffshoreSalvage, error) {
	const q = `SELECT salvage_no, offshore_ref, effective_date, expiry_date, sum_insured, port_of_discharge
		FROM qnm.emea_offshore_salvage WHERE port_of_discharge = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSalvageByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSalvage
	for rows.Next() {
		var r EmeaOffshoreSalvage
		if err := rows.Scan(&r.SalvageNo, &r.OffshoreRef, &r.EffectiveDate, &r.ExpiryDate, &r.SumInsured, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreSalvageByCreatedBy returns every emea offshore salvage matching the created by.
func (s *Store) FindEmeaOffshoreSalvageByCreatedBy(ctx context.Context, createdBy string) ([]EmeaOffshoreSalvage, error) {
	const q = `SELECT salvage_no, offshore_ref, effective_date, expiry_date, sum_insured, port_of_discharge
		FROM qnm.emea_offshore_salvage WHERE created_by = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSalvageByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSalvage
	for rows.Next() {
		var r EmeaOffshoreSalvage
		if err := rows.Scan(&r.SalvageNo, &r.OffshoreRef, &r.EffectiveDate, &r.ExpiryDate, &r.SumInsured, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreSalvageByTaxAmount returns every emea offshore salvage matching the tax amount.
func (s *Store) FindEmeaOffshoreSalvageByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaOffshoreSalvage, error) {
	const q = `SELECT salvage_no, offshore_ref, effective_date, expiry_date, sum_insured, port_of_discharge
		FROM qnm.emea_offshore_salvage WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSalvageByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSalvage
	for rows.Next() {
		var r EmeaOffshoreSalvage
		if err := rows.Scan(&r.SalvageNo, &r.OffshoreRef, &r.EffectiveDate, &r.ExpiryDate, &r.SumInsured, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreSalvageWithinLimit2 validates emea offshore salvage once the treaty year rolls over.
func IsEmeaOffshoreSalvageWithinLimit2(amount float64, ceiling float64) bool {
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

