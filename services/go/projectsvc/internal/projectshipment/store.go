// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectShipmentByShipmentNo returns every project shipment matching the shipment no.
func (s *Store) FindProjectShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]ProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg
		FROM qnm.project_shipment WHERE shipment_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectShipment
	for rows.Next() {
		var r ProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.EffectiveDate, &r.SumInsured, &r.LineCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectShipmentByGrossWeightKg returns every project shipment matching the gross weight kg.
func (s *Store) FindProjectShipmentByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg
		FROM qnm.project_shipment WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindProjectShipmentByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ProjectShipment
	for rows.Next() {
		var r ProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.EffectiveDate, &r.SumInsured, &r.LineCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectShipmentWithinTolerance2 flags project shipment for the claims handler queue.
func IsProjectShipmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsProjectShipmentWithinTolerance3 reports on project shipment for the quarter-end accrual.
func IsProjectShipmentWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindProjectShipmentByGrossAmount returns every project shipment matching the gross amount.
func (s *Store) FindProjectShipmentByGrossAmount(ctx context.Context, grossAmount float64) ([]ProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg
		FROM qnm.project_shipment WHERE gross_amount = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectShipmentByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ProjectShipment
	for rows.Next() {
		var r ProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.EffectiveDate, &r.SumInsured, &r.LineCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectShipmentByGrossWeightKg2 returns every project shipment matching the gross weight kg.
func (s *Store) FindProjectShipmentByGrossWeightKg2(ctx context.Context, grossWeightKg float64) ([]ProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg
		FROM qnm.project_shipment WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindProjectShipmentByGrossWeightKg2: %w", err)
	}
	defer rows.Close()
	var out []ProjectShipment
	for rows.Next() {
		var r ProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.EffectiveDate, &r.SumInsured, &r.LineCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectShipmentWithinLimit2 re-rates project shipment so finance can reconcile.
func IsProjectShipmentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsProjectShipmentWithinTolerance4 allocates project shipment for the monthly bordereau.
func IsProjectShipmentWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindProjectShipmentByGrossWeightKg3 returns every project shipment matching the gross weight kg.
func (s *Store) FindProjectShipmentByGrossWeightKg3(ctx context.Context, grossWeightKg float64) ([]ProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg
		FROM qnm.project_shipment WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindProjectShipmentByGrossWeightKg3: %w", err)
	}
	defer rows.Close()
	var out []ProjectShipment
	for rows.Next() {
		var r ProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.EffectiveDate, &r.SumInsured, &r.LineCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

