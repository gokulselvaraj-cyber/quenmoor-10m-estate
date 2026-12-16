// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoShipmentByShipmentNo returns every cargo shipment matching the shipment no.
func (s *Store) FindCargoShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]CargoShipment, error) {
	const q = `SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count
		FROM qnm.cargo_shipment WHERE shipment_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []CargoShipment
	for rows.Next() {
		var r CargoShipment
		if err := rows.Scan(&r.ShipmentNo, &r.CargoRef, &r.LienFlag, &r.CreatedBy, &r.ReserveAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoShipmentWithinAppetite2 extracts cargo shipment for the quarter-end accrual.
func IsCargoShipmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsCargoShipmentWithinAuthority2 loads cargo shipment when the surveyor report arrives.
func IsCargoShipmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindCargoShipmentByPriority returns every cargo shipment matching the priority.
func (s *Store) FindCargoShipmentByPriority(ctx context.Context, priority int) ([]CargoShipment, error) {
	const q = `SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count
		FROM qnm.cargo_shipment WHERE priority = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindCargoShipmentByPriority: %w", err)
	}
	defer rows.Close()
	var out []CargoShipment
	for rows.Next() {
		var r CargoShipment
		if err := rows.Scan(&r.ShipmentNo, &r.CargoRef, &r.LienFlag, &r.CreatedBy, &r.ReserveAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoShipmentByRemarks returns every cargo shipment matching the remarks.
func (s *Store) FindCargoShipmentByRemarks(ctx context.Context, remarks string) ([]CargoShipment, error) {
	const q = `SELECT shipment_no, cargo_ref, lien_flag, created_by, reserve_amount, container_count
		FROM qnm.cargo_shipment WHERE remarks = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindCargoShipmentByRemarks: %w", err)
	}
	defer rows.Close()
	var out []CargoShipment
	for rows.Next() {
		var r CargoShipment
		if err := rows.Scan(&r.ShipmentNo, &r.CargoRef, &r.LienFlag, &r.CreatedBy, &r.ReserveAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoShipmentWithinAppetite3 reports on cargo shipment before it reaches the ledger.
func IsCargoShipmentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsCargoShipmentWithinTolerance7 allocates cargo shipment so finance can reconcile.
func IsCargoShipmentWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsCargoShipmentWithinAuthority3 recalculates cargo shipment so finance can reconcile.
func IsCargoShipmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsCargoShipmentWithinTolerance8 screens cargo shipment so finance can reconcile.
func IsCargoShipmentWithinTolerance8(amount float64, ceiling float64) bool {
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

// IsCargoShipmentWithinAppetite4 screens cargo shipment after the broker amends the slip.
func IsCargoShipmentWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsCargoShipmentWithinAuthority4 reconciles cargo shipment ahead of the audit cut-off.
func IsCargoShipmentWithinAuthority4(amount float64, ceiling float64) bool {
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

