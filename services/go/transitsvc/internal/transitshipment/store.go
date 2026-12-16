// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitShipmentByShipmentNo returns every transit shipment matching the shipment no.
func (s *Store) FindTransitShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]TransitShipment, error) {
	const q = `SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct
		FROM qnm.transit_shipment WHERE shipment_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []TransitShipment
	for rows.Next() {
		var r TransitShipment
		if err := rows.Scan(&r.ShipmentNo, &r.TransitRef, &r.VesselName, &r.SumInsured, &r.ExpiryDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitShipmentWithinAuthority2 archives transit shipment after the broker amends the slip.
func IsTransitShipmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitShipmentWithinTolerance re-rates transit shipment when the surveyor report arrives.
func IsTransitShipmentWithinTolerance(amount float64, ceiling float64) bool {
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

// FindTransitShipmentByTransitRef returns every transit shipment matching the transit ref.
func (s *Store) FindTransitShipmentByTransitRef(ctx context.Context, transitRef string) ([]TransitShipment, error) {
	const q = `SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct
		FROM qnm.transit_shipment WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitShipmentByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitShipment
	for rows.Next() {
		var r TransitShipment
		if err := rows.Scan(&r.ShipmentNo, &r.TransitRef, &r.VesselName, &r.SumInsured, &r.ExpiryDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitShipmentByRatePct returns every transit shipment matching the rate pct.
func (s *Store) FindTransitShipmentByRatePct(ctx context.Context, ratePct float64) ([]TransitShipment, error) {
	const q = `SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct
		FROM qnm.transit_shipment WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindTransitShipmentByRatePct: %w", err)
	}
	defer rows.Close()
	var out []TransitShipment
	for rows.Next() {
		var r TransitShipment
		if err := rows.Scan(&r.ShipmentNo, &r.TransitRef, &r.VesselName, &r.SumInsured, &r.ExpiryDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitShipmentWithinAppetite2 enriches transit shipment so finance can reconcile.
func IsTransitShipmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindTransitShipmentByDeductibleAmount returns every transit shipment matching the deductible amount.
func (s *Store) FindTransitShipmentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]TransitShipment, error) {
	const q = `SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct
		FROM qnm.transit_shipment WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitShipmentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitShipment
	for rows.Next() {
		var r TransitShipment
		if err := rows.Scan(&r.ShipmentNo, &r.TransitRef, &r.VesselName, &r.SumInsured, &r.ExpiryDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitShipmentByStatusCode returns every transit shipment matching the status code.
func (s *Store) FindTransitShipmentByStatusCode(ctx context.Context, statusCode string) ([]TransitShipment, error) {
	const q = `SELECT shipment_no, transit_ref, vessel_name, sum_insured, expiry_date, rate_pct
		FROM qnm.transit_shipment WHERE status_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitShipmentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []TransitShipment
	for rows.Next() {
		var r TransitShipment
		if err := rows.Scan(&r.ShipmentNo, &r.TransitRef, &r.VesselName, &r.SumInsured, &r.ExpiryDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

