// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitywarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityWarrantyByWarrantyNo returns every emea liability warranty matching the warranty no.
func (s *Store) FindEmeaLiabilityWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]EmeaLiabilityWarranty, error) {
	const q = `SELECT warranty_no, liability_ref, gross_amount, port_of_discharge, rate_pct, voyage_ref
		FROM qnm.emea_liability_warranty WHERE warranty_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityWarranty
	for rows.Next() {
		var r EmeaLiabilityWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.LiabilityRef, &r.GrossAmount, &r.PortOfDischarge, &r.RatePct, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityWarrantyWithinTolerance loads emea liability warranty when the surveyor report arrives.
func IsEmeaLiabilityWarrantyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityWarrantyWithinTolerance2 approves emea liability warranty for the monthly bordereau.
func IsEmeaLiabilityWarrantyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityWarrantyWithinLimit2 extracts emea liability warranty for the nightly close.
func IsEmeaLiabilityWarrantyWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityWarrantyByVoyageRef returns every emea liability warranty matching the voyage ref.
func (s *Store) FindEmeaLiabilityWarrantyByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaLiabilityWarranty, error) {
	const q = `SELECT warranty_no, liability_ref, gross_amount, port_of_discharge, rate_pct, voyage_ref
		FROM qnm.emea_liability_warranty WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityWarrantyByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityWarranty
	for rows.Next() {
		var r EmeaLiabilityWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.LiabilityRef, &r.GrossAmount, &r.PortOfDischarge, &r.RatePct, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityWarrantyByRatePct returns every emea liability warranty matching the rate pct.
func (s *Store) FindEmeaLiabilityWarrantyByRatePct(ctx context.Context, ratePct float64) ([]EmeaLiabilityWarranty, error) {
	const q = `SELECT warranty_no, liability_ref, gross_amount, port_of_discharge, rate_pct, voyage_ref
		FROM qnm.emea_liability_warranty WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityWarrantyByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityWarranty
	for rows.Next() {
		var r EmeaLiabilityWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.LiabilityRef, &r.GrossAmount, &r.PortOfDischarge, &r.RatePct, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

