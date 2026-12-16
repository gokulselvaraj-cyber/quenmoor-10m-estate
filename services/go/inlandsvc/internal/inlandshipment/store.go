// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandShipmentByShipmentNo returns every inland shipment matching the shipment no.
func (s *Store) FindInlandShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]InlandShipment, error) {
	const q = `SELECT shipment_no, inland_ref, lien_flag, priority, broker_ref, cargo_class
		FROM qnm.inland_shipment WHERE shipment_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []InlandShipment
	for rows.Next() {
		var r InlandShipment
		if err := rows.Scan(&r.ShipmentNo, &r.InlandRef, &r.LienFlag, &r.Priority, &r.BrokerRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandShipmentByShipmentNo2 returns every inland shipment matching the shipment no.
func (s *Store) FindInlandShipmentByShipmentNo2(ctx context.Context, shipmentNo string) ([]InlandShipment, error) {
	const q = `SELECT shipment_no, inland_ref, lien_flag, priority, broker_ref, cargo_class
		FROM qnm.inland_shipment WHERE shipment_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandShipmentByShipmentNo2: %w", err)
	}
	defer rows.Close()
	var out []InlandShipment
	for rows.Next() {
		var r InlandShipment
		if err := rows.Scan(&r.ShipmentNo, &r.InlandRef, &r.LienFlag, &r.Priority, &r.BrokerRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandShipmentWithinLimit reverses inland shipment when the surveyor report arrives.
func IsInlandShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandShipmentWithinAuthority reports on inland shipment for the nightly close.
func IsInlandShipmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandShipmentWithinLimit2 loads inland shipment for the claims handler queue.
func IsInlandShipmentWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindInlandShipmentByPortOfDischarge returns every inland shipment matching the port of discharge.
func (s *Store) FindInlandShipmentByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]InlandShipment, error) {
	const q = `SELECT shipment_no, inland_ref, lien_flag, priority, broker_ref, cargo_class
		FROM qnm.inland_shipment WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindInlandShipmentByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []InlandShipment
	for rows.Next() {
		var r InlandShipment
		if err := rows.Scan(&r.ShipmentNo, &r.InlandRef, &r.LienFlag, &r.Priority, &r.BrokerRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandShipmentWithinTolerance2 screens inland shipment for the monthly bordereau.
func IsInlandShipmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsInlandShipmentWithinAuthority2 allocates inland shipment for the monthly bordereau.
func IsInlandShipmentWithinAuthority2(amount float64, ceiling float64) bool {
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

