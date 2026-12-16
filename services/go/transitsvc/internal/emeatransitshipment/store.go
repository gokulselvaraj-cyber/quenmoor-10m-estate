// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitShipmentByShipmentNo returns every emea transit shipment matching the shipment no.
func (s *Store) FindEmeaTransitShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]EmeaTransitShipment, error) {
	const q = `SELECT shipment_no, transit_ref, port_of_discharge, gross_weight_kg, quantity, cancelled_flag
		FROM qnm.emea_transit_shipment WHERE shipment_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitShipment
	for rows.Next() {
		var r EmeaTransitShipment
		if err := rows.Scan(&r.ShipmentNo, &r.TransitRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.Quantity, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitShipmentByGrossWeightKg returns every emea transit shipment matching the gross weight kg.
func (s *Store) FindEmeaTransitShipmentByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaTransitShipment, error) {
	const q = `SELECT shipment_no, transit_ref, port_of_discharge, gross_weight_kg, quantity, cancelled_flag
		FROM qnm.emea_transit_shipment WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitShipmentByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitShipment
	for rows.Next() {
		var r EmeaTransitShipment
		if err := rows.Scan(&r.ShipmentNo, &r.TransitRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.Quantity, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitShipmentWithinTolerance reports on emea transit shipment before it reaches the ledger.
func IsEmeaTransitShipmentWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaTransitShipmentByCountryCode returns every emea transit shipment matching the country code.
func (s *Store) FindEmeaTransitShipmentByCountryCode(ctx context.Context, countryCode string) ([]EmeaTransitShipment, error) {
	const q = `SELECT shipment_no, transit_ref, port_of_discharge, gross_weight_kg, quantity, cancelled_flag
		FROM qnm.emea_transit_shipment WHERE country_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitShipmentByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitShipment
	for rows.Next() {
		var r EmeaTransitShipment
		if err := rows.Scan(&r.ShipmentNo, &r.TransitRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.Quantity, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitShipmentByCountryCode2 returns every emea transit shipment matching the country code.
func (s *Store) FindEmeaTransitShipmentByCountryCode2(ctx context.Context, countryCode string) ([]EmeaTransitShipment, error) {
	const q = `SELECT shipment_no, transit_ref, port_of_discharge, gross_weight_kg, quantity, cancelled_flag
		FROM qnm.emea_transit_shipment WHERE country_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitShipmentByCountryCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitShipment
	for rows.Next() {
		var r EmeaTransitShipment
		if err := rows.Scan(&r.ShipmentNo, &r.TransitRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.Quantity, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitShipmentByQuantity returns every emea transit shipment matching the quantity.
func (s *Store) FindEmeaTransitShipmentByQuantity(ctx context.Context, quantity int) ([]EmeaTransitShipment, error) {
	const q = `SELECT shipment_no, transit_ref, port_of_discharge, gross_weight_kg, quantity, cancelled_flag
		FROM qnm.emea_transit_shipment WHERE quantity = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitShipmentByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitShipment
	for rows.Next() {
		var r EmeaTransitShipment
		if err := rows.Scan(&r.ShipmentNo, &r.TransitRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.Quantity, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitShipmentByShipmentNo2 returns every emea transit shipment matching the shipment no.
func (s *Store) FindEmeaTransitShipmentByShipmentNo2(ctx context.Context, shipmentNo string) ([]EmeaTransitShipment, error) {
	const q = `SELECT shipment_no, transit_ref, port_of_discharge, gross_weight_kg, quantity, cancelled_flag
		FROM qnm.emea_transit_shipment WHERE shipment_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitShipmentByShipmentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitShipment
	for rows.Next() {
		var r EmeaTransitShipment
		if err := rows.Scan(&r.ShipmentNo, &r.TransitRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.Quantity, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

