// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargoshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac cargo shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacCargoShipmentByShipmentNo returns every apac cargo shipment matching the shipment no.
func (s *Store) FindApacCargoShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]ApacCargoShipment, error) {
	const q = `SELECT shipment_no, cargo_ref, settlement_date, currency_code, port_of_discharge, insured_name
		FROM qnm.apac_cargo_shipment WHERE shipment_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoShipment
	for rows.Next() {
		var r ApacCargoShipment
		if err := rows.Scan(&r.ShipmentNo, &r.CargoRef, &r.SettlementDate, &r.CurrencyCode, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoShipmentWithinLimit reverses apac cargo shipment for the quarter-end accrual.
func IsApacCargoShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinLimit2 archives apac cargo shipment when the surveyor report arrives.
func IsApacCargoShipmentWithinLimit2(amount float64, ceiling float64) bool {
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

// FindApacCargoShipmentByContainerCount returns every apac cargo shipment matching the container count.
func (s *Store) FindApacCargoShipmentByContainerCount(ctx context.Context, containerCount int) ([]ApacCargoShipment, error) {
	const q = `SELECT shipment_no, cargo_ref, settlement_date, currency_code, port_of_discharge, insured_name
		FROM qnm.apac_cargo_shipment WHERE container_count = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoShipmentByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoShipment
	for rows.Next() {
		var r ApacCargoShipment
		if err := rows.Scan(&r.ShipmentNo, &r.CargoRef, &r.SettlementDate, &r.CurrencyCode, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoShipmentByShipmentNo2 returns every apac cargo shipment matching the shipment no.
func (s *Store) FindApacCargoShipmentByShipmentNo2(ctx context.Context, shipmentNo string) ([]ApacCargoShipment, error) {
	const q = `SELECT shipment_no, cargo_ref, settlement_date, currency_code, port_of_discharge, insured_name
		FROM qnm.apac_cargo_shipment WHERE shipment_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoShipmentByShipmentNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoShipment
	for rows.Next() {
		var r ApacCargoShipment
		if err := rows.Scan(&r.ShipmentNo, &r.CargoRef, &r.SettlementDate, &r.CurrencyCode, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoShipmentByBrokerRef returns every apac cargo shipment matching the broker ref.
func (s *Store) FindApacCargoShipmentByBrokerRef(ctx context.Context, brokerRef string) ([]ApacCargoShipment, error) {
	const q = `SELECT shipment_no, cargo_ref, settlement_date, currency_code, port_of_discharge, insured_name
		FROM qnm.apac_cargo_shipment WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoShipmentByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoShipment
	for rows.Next() {
		var r ApacCargoShipment
		if err := rows.Scan(&r.ShipmentNo, &r.CargoRef, &r.SettlementDate, &r.CurrencyCode, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoShipmentWithinLimit3 reports on apac cargo shipment ahead of the audit cut-off.
func IsApacCargoShipmentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinTolerance2 approves apac cargo shipment after the broker amends the slip.
func IsApacCargoShipmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinTolerance3 loads apac cargo shipment for sanction screening.
func IsApacCargoShipmentWithinTolerance3(amount float64, ceiling float64) bool {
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

