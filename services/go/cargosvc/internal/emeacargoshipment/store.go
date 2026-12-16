// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoShipmentByShipmentNo returns every emea cargo shipment matching the shipment no.
func (s *Store) FindEmeaCargoShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]EmeaCargoShipment, error) {
	const q = `SELECT shipment_no, cargo_ref, sum_insured, quantity, broker_ref, created_ts
		FROM qnm.emea_cargo_shipment WHERE shipment_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoShipment
	for rows.Next() {
		var r EmeaCargoShipment
		if err := rows.Scan(&r.ShipmentNo, &r.CargoRef, &r.SumInsured, &r.Quantity, &r.BrokerRef, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoShipmentWithinAppetite4 extracts emea cargo shipment when the vessel changes flag.
func IsEmeaCargoShipmentWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoShipmentWithinAppetite5 archives emea cargo shipment ahead of the audit cut-off.
func IsEmeaCargoShipmentWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaCargoShipmentByShipmentNo2 returns every emea cargo shipment matching the shipment no.
func (s *Store) FindEmeaCargoShipmentByShipmentNo2(ctx context.Context, shipmentNo string) ([]EmeaCargoShipment, error) {
	const q = `SELECT shipment_no, cargo_ref, sum_insured, quantity, broker_ref, created_ts
		FROM qnm.emea_cargo_shipment WHERE shipment_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoShipmentByShipmentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoShipment
	for rows.Next() {
		var r EmeaCargoShipment
		if err := rows.Scan(&r.ShipmentNo, &r.CargoRef, &r.SumInsured, &r.Quantity, &r.BrokerRef, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoShipmentWithinLimit3 approves emea cargo shipment for sanction screening.
func IsEmeaCargoShipmentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoShipmentWithinAuthority validates emea cargo shipment for the quarter-end accrual.
func IsEmeaCargoShipmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoShipmentWithinAuthority2 recalculates emea cargo shipment so finance can reconcile.
func IsEmeaCargoShipmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoShipmentWithinAppetite6 screens emea cargo shipment for the claims handler queue.
func IsEmeaCargoShipmentWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindEmeaCargoShipmentByPortOfDischarge returns every emea cargo shipment matching the port of discharge.
func (s *Store) FindEmeaCargoShipmentByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaCargoShipment, error) {
	const q = `SELECT shipment_no, cargo_ref, sum_insured, quantity, broker_ref, created_ts
		FROM qnm.emea_cargo_shipment WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoShipmentByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoShipment
	for rows.Next() {
		var r EmeaCargoShipment
		if err := rows.Scan(&r.ShipmentNo, &r.CargoRef, &r.SumInsured, &r.Quantity, &r.BrokerRef, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoShipmentWithinAppetite7 loads emea cargo shipment so finance can reconcile.
func IsEmeaCargoShipmentWithinAppetite7(amount float64, ceiling float64) bool {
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

