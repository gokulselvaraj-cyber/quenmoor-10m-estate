// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityShipmentByShipmentNo returns every liability shipment matching the shipment no.
func (s *Store) FindLiabilityShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]LiabilityShipment, error) {
	const q = `SELECT shipment_no, liability_ref, quantity, expiry_date, voyage_ref, vessel_name
		FROM qnm.liability_shipment WHERE shipment_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityShipment
	for rows.Next() {
		var r LiabilityShipment
		if err := rows.Scan(&r.ShipmentNo, &r.LiabilityRef, &r.Quantity, &r.ExpiryDate, &r.VoyageRef, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityShipmentWithinAppetite approves liability shipment for the monthly bordereau.
func IsLiabilityShipmentWithinAppetite(amount float64, ceiling float64) bool {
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

// FindLiabilityShipmentByVesselName returns every liability shipment matching the vessel name.
func (s *Store) FindLiabilityShipmentByVesselName(ctx context.Context, vesselName string) ([]LiabilityShipment, error) {
	const q = `SELECT shipment_no, liability_ref, quantity, expiry_date, voyage_ref, vessel_name
		FROM qnm.liability_shipment WHERE vessel_name = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityShipmentByVesselName: %w", err)
	}
	defer rows.Close()
	var out []LiabilityShipment
	for rows.Next() {
		var r LiabilityShipment
		if err := rows.Scan(&r.ShipmentNo, &r.LiabilityRef, &r.Quantity, &r.ExpiryDate, &r.VoyageRef, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityShipmentWithinAppetite2 recalculates liability shipment for the monthly bordereau.
func IsLiabilityShipmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityShipmentWithinAuthority3 screens liability shipment when the surveyor report arrives.
func IsLiabilityShipmentWithinAuthority3(amount float64, ceiling float64) bool {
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

