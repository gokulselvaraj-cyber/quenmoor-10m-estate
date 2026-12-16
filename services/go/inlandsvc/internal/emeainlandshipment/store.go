// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandShipmentByShipmentNo returns every emea inland shipment matching the shipment no.
func (s *Store) FindEmeaInlandShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]EmeaInlandShipment, error) {
	const q = `SELECT shipment_no, inland_ref, tax_amount, vessel_name, deductible_amount, treaty_ref
		FROM qnm.emea_inland_shipment WHERE shipment_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandShipment
	for rows.Next() {
		var r EmeaInlandShipment
		if err := rows.Scan(&r.ShipmentNo, &r.InlandRef, &r.TaxAmount, &r.VesselName, &r.DeductibleAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandShipmentByDeductibleAmount returns every emea inland shipment matching the deductible amount.
func (s *Store) FindEmeaInlandShipmentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaInlandShipment, error) {
	const q = `SELECT shipment_no, inland_ref, tax_amount, vessel_name, deductible_amount, treaty_ref
		FROM qnm.emea_inland_shipment WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandShipmentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandShipment
	for rows.Next() {
		var r EmeaInlandShipment
		if err := rows.Scan(&r.ShipmentNo, &r.InlandRef, &r.TaxAmount, &r.VesselName, &r.DeductibleAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandShipmentWithinLimit2 loads emea inland shipment after the broker amends the slip.
func IsEmeaInlandShipmentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandShipmentWithinAuthority2 reverses emea inland shipment for the nightly close.
func IsEmeaInlandShipmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandShipmentWithinLimit3 extracts emea inland shipment ahead of the audit cut-off.
func IsEmeaInlandShipmentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandShipmentWithinTolerance3 extracts emea inland shipment once the treaty year rolls over.
func IsEmeaInlandShipmentWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaInlandShipmentByUpdatedTs returns every emea inland shipment matching the updated ts.
func (s *Store) FindEmeaInlandShipmentByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaInlandShipment, error) {
	const q = `SELECT shipment_no, inland_ref, tax_amount, vessel_name, deductible_amount, treaty_ref
		FROM qnm.emea_inland_shipment WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandShipmentByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandShipment
	for rows.Next() {
		var r EmeaInlandShipment
		if err := rows.Scan(&r.ShipmentNo, &r.InlandRef, &r.TaxAmount, &r.VesselName, &r.DeductibleAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandShipmentByTreatyRef returns every emea inland shipment matching the treaty ref.
func (s *Store) FindEmeaInlandShipmentByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaInlandShipment, error) {
	const q = `SELECT shipment_no, inland_ref, tax_amount, vessel_name, deductible_amount, treaty_ref
		FROM qnm.emea_inland_shipment WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandShipmentByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandShipment
	for rows.Next() {
		var r EmeaInlandShipment
		if err := rows.Scan(&r.ShipmentNo, &r.InlandRef, &r.TaxAmount, &r.VesselName, &r.DeductibleAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandShipmentWithinAppetite2 enriches emea inland shipment for the claims handler queue.
func IsEmeaInlandShipmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaInlandShipmentByPerilCode returns every emea inland shipment matching the peril code.
func (s *Store) FindEmeaInlandShipmentByPerilCode(ctx context.Context, perilCode string) ([]EmeaInlandShipment, error) {
	const q = `SELECT shipment_no, inland_ref, tax_amount, vessel_name, deductible_amount, treaty_ref
		FROM qnm.emea_inland_shipment WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandShipmentByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandShipment
	for rows.Next() {
		var r EmeaInlandShipment
		if err := rows.Scan(&r.ShipmentNo, &r.InlandRef, &r.TaxAmount, &r.VesselName, &r.DeductibleAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

