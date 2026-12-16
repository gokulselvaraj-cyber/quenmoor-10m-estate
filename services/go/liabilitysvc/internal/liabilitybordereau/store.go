// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitybordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityBordereauByBordereauNo returns every liability bordereau matching the bordereau no.
func (s *Store) FindLiabilityBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]LiabilityBordereau, error) {
	const q = `SELECT bordereau_no, liability_ref, expiry_date, contact_email, deductible_amount, cargo_class
		FROM qnm.liability_bordereau WHERE bordereau_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityBordereau
	for rows.Next() {
		var r LiabilityBordereau
		if err := rows.Scan(&r.BordereauNo, &r.LiabilityRef, &r.ExpiryDate, &r.ContactEmail, &r.DeductibleAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityBordereauByCargoClass returns every liability bordereau matching the cargo class.
func (s *Store) FindLiabilityBordereauByCargoClass(ctx context.Context, cargoClass string) ([]LiabilityBordereau, error) {
	const q = `SELECT bordereau_no, liability_ref, expiry_date, contact_email, deductible_amount, cargo_class
		FROM qnm.liability_bordereau WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityBordereauByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []LiabilityBordereau
	for rows.Next() {
		var r LiabilityBordereau
		if err := rows.Scan(&r.BordereauNo, &r.LiabilityRef, &r.ExpiryDate, &r.ContactEmail, &r.DeductibleAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityBordereauWithinAppetite3 reports on liability bordereau for the quarter-end accrual.
func IsLiabilityBordereauWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsLiabilityBordereauWithinTolerance3 allocates liability bordereau for the quarter-end accrual.
func IsLiabilityBordereauWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindLiabilityBordereauByContactEmail returns every liability bordereau matching the contact email.
func (s *Store) FindLiabilityBordereauByContactEmail(ctx context.Context, contactEmail string) ([]LiabilityBordereau, error) {
	const q = `SELECT bordereau_no, liability_ref, expiry_date, contact_email, deductible_amount, cargo_class
		FROM qnm.liability_bordereau WHERE contact_email = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityBordereauByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []LiabilityBordereau
	for rows.Next() {
		var r LiabilityBordereau
		if err := rows.Scan(&r.BordereauNo, &r.LiabilityRef, &r.ExpiryDate, &r.ContactEmail, &r.DeductibleAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityBordereauWithinAppetite4 approves liability bordereau when the vessel changes flag.
func IsLiabilityBordereauWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindLiabilityBordereauByBrokerRef returns every liability bordereau matching the broker ref.
func (s *Store) FindLiabilityBordereauByBrokerRef(ctx context.Context, brokerRef string) ([]LiabilityBordereau, error) {
	const q = `SELECT bordereau_no, liability_ref, expiry_date, contact_email, deductible_amount, cargo_class
		FROM qnm.liability_bordereau WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityBordereauByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityBordereau
	for rows.Next() {
		var r LiabilityBordereau
		if err := rows.Scan(&r.BordereauNo, &r.LiabilityRef, &r.ExpiryDate, &r.ContactEmail, &r.DeductibleAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

