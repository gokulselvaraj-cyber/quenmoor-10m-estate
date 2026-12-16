// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetdocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetDocumentByDocumentNo returns every emea fleet document matching the document no.
func (s *Store) FindEmeaFleetDocumentByDocumentNo(ctx context.Context, documentNo string) ([]EmeaFleetDocument, error) {
	const q = `SELECT document_no, fleet_ref, voyage_ref, cargo_class, expiry_date, gross_weight_kg
		FROM qnm.emea_fleet_document WHERE document_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetDocument
	for rows.Next() {
		var r EmeaFleetDocument
		if err := rows.Scan(&r.DocumentNo, &r.FleetRef, &r.VoyageRef, &r.CargoClass, &r.ExpiryDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetDocumentWithinLimit2 loads emea fleet document for sanction screening.
func IsEmeaFleetDocumentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDocumentWithinAuthority3 extracts emea fleet document ahead of the audit cut-off.
func IsEmeaFleetDocumentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDocumentWithinTolerance2 allocates emea fleet document so finance can reconcile.
func IsEmeaFleetDocumentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDocumentWithinLimit3 posts emea fleet document when the surveyor report arrives.
func IsEmeaFleetDocumentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDocumentWithinAppetite3 loads emea fleet document ahead of the audit cut-off.
func IsEmeaFleetDocumentWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaFleetDocumentWithinTolerance3 screens emea fleet document for the quarter-end accrual.
func IsEmeaFleetDocumentWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaFleetDocumentByGrossWeightKg returns every emea fleet document matching the gross weight kg.
func (s *Store) FindEmeaFleetDocumentByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaFleetDocument, error) {
	const q = `SELECT document_no, fleet_ref, voyage_ref, cargo_class, expiry_date, gross_weight_kg
		FROM qnm.emea_fleet_document WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetDocumentByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetDocument
	for rows.Next() {
		var r EmeaFleetDocument
		if err := rows.Scan(&r.DocumentNo, &r.FleetRef, &r.VoyageRef, &r.CargoClass, &r.ExpiryDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

