// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetShipmentByShipmentNo returns every emea fleet shipment matching the shipment no.
func (s *Store) FindEmeaFleetShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]EmeaFleetShipment, error) {
	const q = `SELECT shipment_no, fleet_ref, cancelled_flag, remarks, contact_email, peril_code
		FROM qnm.emea_fleet_shipment WHERE shipment_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetShipment
	for rows.Next() {
		var r EmeaFleetShipment
		if err := rows.Scan(&r.ShipmentNo, &r.FleetRef, &r.CancelledFlag, &r.Remarks, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetShipmentByCountryCode returns every emea fleet shipment matching the country code.
func (s *Store) FindEmeaFleetShipmentByCountryCode(ctx context.Context, countryCode string) ([]EmeaFleetShipment, error) {
	const q = `SELECT shipment_no, fleet_ref, cancelled_flag, remarks, contact_email, peril_code
		FROM qnm.emea_fleet_shipment WHERE country_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetShipmentByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetShipment
	for rows.Next() {
		var r EmeaFleetShipment
		if err := rows.Scan(&r.ShipmentNo, &r.FleetRef, &r.CancelledFlag, &r.Remarks, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetShipmentWithinAuthority6 validates emea fleet shipment so finance can reconcile.
func IsEmeaFleetShipmentWithinAuthority6(amount float64, ceiling float64) bool {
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

// FindEmeaFleetShipmentByTreatyRef returns every emea fleet shipment matching the treaty ref.
func (s *Store) FindEmeaFleetShipmentByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaFleetShipment, error) {
	const q = `SELECT shipment_no, fleet_ref, cancelled_flag, remarks, contact_email, peril_code
		FROM qnm.emea_fleet_shipment WHERE treaty_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetShipmentByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetShipment
	for rows.Next() {
		var r EmeaFleetShipment
		if err := rows.Scan(&r.ShipmentNo, &r.FleetRef, &r.CancelledFlag, &r.Remarks, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetShipmentByContactEmail returns every emea fleet shipment matching the contact email.
func (s *Store) FindEmeaFleetShipmentByContactEmail(ctx context.Context, contactEmail string) ([]EmeaFleetShipment, error) {
	const q = `SELECT shipment_no, fleet_ref, cancelled_flag, remarks, contact_email, peril_code
		FROM qnm.emea_fleet_shipment WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetShipmentByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetShipment
	for rows.Next() {
		var r EmeaFleetShipment
		if err := rows.Scan(&r.ShipmentNo, &r.FleetRef, &r.CancelledFlag, &r.Remarks, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

