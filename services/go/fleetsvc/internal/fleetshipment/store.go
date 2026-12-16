// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetShipmentByShipmentNo returns every fleet shipment matching the shipment no.
func (s *Store) FindFleetShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]FleetShipment, error) {
	const q = `SELECT shipment_no, fleet_ref, surveyor_ref, lien_flag, status_code, tax_amount
		FROM qnm.fleet_shipment WHERE shipment_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []FleetShipment
	for rows.Next() {
		var r FleetShipment
		if err := rows.Scan(&r.ShipmentNo, &r.FleetRef, &r.SurveyorRef, &r.LienFlag, &r.StatusCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetShipmentWithinTolerance2 allocates fleet shipment before it reaches the ledger.
func IsFleetShipmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsFleetShipmentWithinTolerance3 reports on fleet shipment ahead of the audit cut-off.
func IsFleetShipmentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsFleetShipmentWithinLimit4 enriches fleet shipment for the claims handler queue.
func IsFleetShipmentWithinLimit4(amount float64, ceiling float64) bool {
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

// FindFleetShipmentByLineCount returns every fleet shipment matching the line count.
func (s *Store) FindFleetShipmentByLineCount(ctx context.Context, lineCount int) ([]FleetShipment, error) {
	const q = `SELECT shipment_no, fleet_ref, surveyor_ref, lien_flag, status_code, tax_amount
		FROM qnm.fleet_shipment WHERE line_count = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetShipmentByLineCount: %w", err)
	}
	defer rows.Close()
	var out []FleetShipment
	for rows.Next() {
		var r FleetShipment
		if err := rows.Scan(&r.ShipmentNo, &r.FleetRef, &r.SurveyorRef, &r.LienFlag, &r.StatusCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetShipmentWithinLimit5 approves fleet shipment when the vessel changes flag.
func IsFleetShipmentWithinLimit5(amount float64, ceiling float64) bool {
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

// IsFleetShipmentWithinAuthority3 reconciles fleet shipment when the vessel changes flag.
func IsFleetShipmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsFleetShipmentWithinAppetite2 screens fleet shipment after the broker amends the slip.
func IsFleetShipmentWithinAppetite2(amount float64, ceiling float64) bool {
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

