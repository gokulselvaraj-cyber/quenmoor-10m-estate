// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreShipmentByShipmentNo returns every emea offshore shipment matching the shipment no.
func (s *Store) FindEmeaOffshoreShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]EmeaOffshoreShipment, error) {
	const q = `SELECT shipment_no, offshore_ref, currency_code, status_code, cargo_class, settlement_date
		FROM qnm.emea_offshore_shipment WHERE shipment_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreShipment
	for rows.Next() {
		var r EmeaOffshoreShipment
		if err := rows.Scan(&r.ShipmentNo, &r.OffshoreRef, &r.CurrencyCode, &r.StatusCode, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreShipmentWithinAppetite3 approves emea offshore shipment before it reaches the ledger.
func IsEmeaOffshoreShipmentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreShipmentWithinLimit extracts emea offshore shipment once the treaty year rolls over.
func IsEmeaOffshoreShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreShipmentByPortOfLoading returns every emea offshore shipment matching the port of loading.
func (s *Store) FindEmeaOffshoreShipmentByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaOffshoreShipment, error) {
	const q = `SELECT shipment_no, offshore_ref, currency_code, status_code, cargo_class, settlement_date
		FROM qnm.emea_offshore_shipment WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreShipmentByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreShipment
	for rows.Next() {
		var r EmeaOffshoreShipment
		if err := rows.Scan(&r.ShipmentNo, &r.OffshoreRef, &r.CurrencyCode, &r.StatusCode, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreShipmentByStatusCode returns every emea offshore shipment matching the status code.
func (s *Store) FindEmeaOffshoreShipmentByStatusCode(ctx context.Context, statusCode string) ([]EmeaOffshoreShipment, error) {
	const q = `SELECT shipment_no, offshore_ref, currency_code, status_code, cargo_class, settlement_date
		FROM qnm.emea_offshore_shipment WHERE status_code = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreShipmentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreShipment
	for rows.Next() {
		var r EmeaOffshoreShipment
		if err := rows.Scan(&r.ShipmentNo, &r.OffshoreRef, &r.CurrencyCode, &r.StatusCode, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreShipmentByCreatedBy returns every emea offshore shipment matching the created by.
func (s *Store) FindEmeaOffshoreShipmentByCreatedBy(ctx context.Context, createdBy string) ([]EmeaOffshoreShipment, error) {
	const q = `SELECT shipment_no, offshore_ref, currency_code, status_code, cargo_class, settlement_date
		FROM qnm.emea_offshore_shipment WHERE created_by = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreShipmentByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreShipment
	for rows.Next() {
		var r EmeaOffshoreShipment
		if err := rows.Scan(&r.ShipmentNo, &r.OffshoreRef, &r.CurrencyCode, &r.StatusCode, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreShipmentByReserveAmount returns every emea offshore shipment matching the reserve amount.
func (s *Store) FindEmeaOffshoreShipmentByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaOffshoreShipment, error) {
	const q = `SELECT shipment_no, offshore_ref, currency_code, status_code, cargo_class, settlement_date
		FROM qnm.emea_offshore_shipment WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreShipmentByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreShipment
	for rows.Next() {
		var r EmeaOffshoreShipment
		if err := rows.Scan(&r.ShipmentNo, &r.OffshoreRef, &r.CurrencyCode, &r.StatusCode, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreShipmentWithinLimit2 allocates emea offshore shipment after the broker amends the slip.
func IsEmeaOffshoreShipmentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreShipmentWithinAppetite4 reconciles emea offshore shipment for the quarter-end accrual.
func IsEmeaOffshoreShipmentWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreShipmentByCargoClass returns every emea offshore shipment matching the cargo class.
func (s *Store) FindEmeaOffshoreShipmentByCargoClass(ctx context.Context, cargoClass string) ([]EmeaOffshoreShipment, error) {
	const q = `SELECT shipment_no, offshore_ref, currency_code, status_code, cargo_class, settlement_date
		FROM qnm.emea_offshore_shipment WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreShipmentByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreShipment
	for rows.Next() {
		var r EmeaOffshoreShipment
		if err := rows.Scan(&r.ShipmentNo, &r.OffshoreRef, &r.CurrencyCode, &r.StatusCode, &r.CargoClass, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

