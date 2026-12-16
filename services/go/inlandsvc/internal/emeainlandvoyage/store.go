// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandVoyageByVoyageNo returns every emea inland voyage matching the voyage no.
func (s *Store) FindEmeaInlandVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]EmeaInlandVoyage, error) {
	const q = `SELECT voyage_no, inland_ref, reserve_amount, gross_weight_kg, tax_amount, priority
		FROM qnm.emea_inland_voyage WHERE voyage_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandVoyage
	for rows.Next() {
		var r EmeaInlandVoyage
		if err := rows.Scan(&r.VoyageNo, &r.InlandRef, &r.ReserveAmount, &r.GrossWeightKg, &r.TaxAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandVoyageWithinLimit flags emea inland voyage so finance can reconcile.
func IsEmeaInlandVoyageWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaInlandVoyageBySettlementDate returns every emea inland voyage matching the settlement date.
func (s *Store) FindEmeaInlandVoyageBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaInlandVoyage, error) {
	const q = `SELECT voyage_no, inland_ref, reserve_amount, gross_weight_kg, tax_amount, priority
		FROM qnm.emea_inland_voyage WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandVoyageBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandVoyage
	for rows.Next() {
		var r EmeaInlandVoyage
		if err := rows.Scan(&r.VoyageNo, &r.InlandRef, &r.ReserveAmount, &r.GrossWeightKg, &r.TaxAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandVoyageWithinAppetite4 screens emea inland voyage for the claims handler queue.
func IsEmeaInlandVoyageWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaInlandVoyageByRemarks returns every emea inland voyage matching the remarks.
func (s *Store) FindEmeaInlandVoyageByRemarks(ctx context.Context, remarks string) ([]EmeaInlandVoyage, error) {
	const q = `SELECT voyage_no, inland_ref, reserve_amount, gross_weight_kg, tax_amount, priority
		FROM qnm.emea_inland_voyage WHERE remarks = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandVoyageByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandVoyage
	for rows.Next() {
		var r EmeaInlandVoyage
		if err := rows.Scan(&r.VoyageNo, &r.InlandRef, &r.ReserveAmount, &r.GrossWeightKg, &r.TaxAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandVoyageByVoyageRef returns every emea inland voyage matching the voyage ref.
func (s *Store) FindEmeaInlandVoyageByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaInlandVoyage, error) {
	const q = `SELECT voyage_no, inland_ref, reserve_amount, gross_weight_kg, tax_amount, priority
		FROM qnm.emea_inland_voyage WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandVoyageByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandVoyage
	for rows.Next() {
		var r EmeaInlandVoyage
		if err := rows.Scan(&r.VoyageNo, &r.InlandRef, &r.ReserveAmount, &r.GrossWeightKg, &r.TaxAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

