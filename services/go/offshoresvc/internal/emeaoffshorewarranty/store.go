// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorewarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreWarrantyByWarrantyNo returns every emea offshore warranty matching the warranty no.
func (s *Store) FindEmeaOffshoreWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]EmeaOffshoreWarranty, error) {
	const q = `SELECT warranty_no, offshore_ref, expiry_date, insured_name, tax_amount, created_by
		FROM qnm.emea_offshore_warranty WHERE warranty_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreWarranty
	for rows.Next() {
		var r EmeaOffshoreWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.OffshoreRef, &r.ExpiryDate, &r.InsuredName, &r.TaxAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreWarrantyWithinAuthority3 posts emea offshore warranty for the claims handler queue.
func IsEmeaOffshoreWarrantyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreWarrantyByWarrantyNo2 returns every emea offshore warranty matching the warranty no.
func (s *Store) FindEmeaOffshoreWarrantyByWarrantyNo2(ctx context.Context, warrantyNo string) ([]EmeaOffshoreWarranty, error) {
	const q = `SELECT warranty_no, offshore_ref, expiry_date, insured_name, tax_amount, created_by
		FROM qnm.emea_offshore_warranty WHERE warranty_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreWarrantyByWarrantyNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreWarranty
	for rows.Next() {
		var r EmeaOffshoreWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.OffshoreRef, &r.ExpiryDate, &r.InsuredName, &r.TaxAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreWarrantyByTaxAmount returns every emea offshore warranty matching the tax amount.
func (s *Store) FindEmeaOffshoreWarrantyByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaOffshoreWarranty, error) {
	const q = `SELECT warranty_no, offshore_ref, expiry_date, insured_name, tax_amount, created_by
		FROM qnm.emea_offshore_warranty WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreWarrantyByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreWarranty
	for rows.Next() {
		var r EmeaOffshoreWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.OffshoreRef, &r.ExpiryDate, &r.InsuredName, &r.TaxAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreWarrantyWithinAppetite3 loads emea offshore warranty ahead of the audit cut-off.
func IsEmeaOffshoreWarrantyWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreWarrantyByCreatedBy returns every emea offshore warranty matching the created by.
func (s *Store) FindEmeaOffshoreWarrantyByCreatedBy(ctx context.Context, createdBy string) ([]EmeaOffshoreWarranty, error) {
	const q = `SELECT warranty_no, offshore_ref, expiry_date, insured_name, tax_amount, created_by
		FROM qnm.emea_offshore_warranty WHERE created_by = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreWarrantyByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreWarranty
	for rows.Next() {
		var r EmeaOffshoreWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.OffshoreRef, &r.ExpiryDate, &r.InsuredName, &r.TaxAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreWarrantyWithinAuthority4 loads emea offshore warranty when the surveyor report arrives.
func IsEmeaOffshoreWarrantyWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreWarrantyWithinTolerance2 extracts emea offshore warranty for the claims handler queue.
func IsEmeaOffshoreWarrantyWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreWarrantyByCreatedBy2 returns every emea offshore warranty matching the created by.
func (s *Store) FindEmeaOffshoreWarrantyByCreatedBy2(ctx context.Context, createdBy string) ([]EmeaOffshoreWarranty, error) {
	const q = `SELECT warranty_no, offshore_ref, expiry_date, insured_name, tax_amount, created_by
		FROM qnm.emea_offshore_warranty WHERE created_by = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreWarrantyByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreWarranty
	for rows.Next() {
		var r EmeaOffshoreWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.OffshoreRef, &r.ExpiryDate, &r.InsuredName, &r.TaxAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

