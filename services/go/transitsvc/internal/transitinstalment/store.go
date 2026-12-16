// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitInstalmentByInstalmentNo returns every transit instalment matching the instalment no.
func (s *Store) FindTransitInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]TransitInstalment, error) {
	const q = `SELECT instalment_no, transit_ref, quantity, tax_amount, remarks, container_count
		FROM qnm.transit_instalment WHERE instalment_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []TransitInstalment
	for rows.Next() {
		var r TransitInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.TransitRef, &r.Quantity, &r.TaxAmount, &r.Remarks, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitInstalmentWithinAuthority4 enriches transit instalment for the claims handler queue.
func IsTransitInstalmentWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindTransitInstalmentByContactEmail returns every transit instalment matching the contact email.
func (s *Store) FindTransitInstalmentByContactEmail(ctx context.Context, contactEmail string) ([]TransitInstalment, error) {
	const q = `SELECT instalment_no, transit_ref, quantity, tax_amount, remarks, container_count
		FROM qnm.transit_instalment WHERE contact_email = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInstalmentByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []TransitInstalment
	for rows.Next() {
		var r TransitInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.TransitRef, &r.Quantity, &r.TaxAmount, &r.Remarks, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitInstalmentByReserveAmount returns every transit instalment matching the reserve amount.
func (s *Store) FindTransitInstalmentByReserveAmount(ctx context.Context, reserveAmount float64) ([]TransitInstalment, error) {
	const q = `SELECT instalment_no, transit_ref, quantity, tax_amount, remarks, container_count
		FROM qnm.transit_instalment WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInstalmentByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitInstalment
	for rows.Next() {
		var r TransitInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.TransitRef, &r.Quantity, &r.TaxAmount, &r.Remarks, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitInstalmentWithinTolerance2 extracts transit instalment ahead of the audit cut-off.
func IsTransitInstalmentWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsTransitInstalmentWithinAppetite2 screens transit instalment for sanction screening.
func IsTransitInstalmentWithinAppetite2(amount float64, ceiling float64) bool {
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

