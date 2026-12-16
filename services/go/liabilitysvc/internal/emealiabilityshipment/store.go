// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea liability shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityShipmentByShipmentNo returns every emea liability shipment matching the shipment no.
func (s *Store) FindEmeaLiabilityShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]EmeaLiabilityShipment, error) {
	const q = `SELECT shipment_no, liability_ref, voyage_ref, gross_amount, cargo_class, expiry_date
		FROM qnm.emea_liability_shipment WHERE shipment_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityShipment
	for rows.Next() {
		var r EmeaLiabilityShipment
		if err := rows.Scan(&r.ShipmentNo, &r.LiabilityRef, &r.VoyageRef, &r.GrossAmount, &r.CargoClass, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityShipmentByCargoClass returns every emea liability shipment matching the cargo class.
func (s *Store) FindEmeaLiabilityShipmentByCargoClass(ctx context.Context, cargoClass string) ([]EmeaLiabilityShipment, error) {
	const q = `SELECT shipment_no, liability_ref, voyage_ref, gross_amount, cargo_class, expiry_date
		FROM qnm.emea_liability_shipment WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityShipmentByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityShipment
	for rows.Next() {
		var r EmeaLiabilityShipment
		if err := rows.Scan(&r.ShipmentNo, &r.LiabilityRef, &r.VoyageRef, &r.GrossAmount, &r.CargoClass, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityShipmentByShipmentNo2 returns every emea liability shipment matching the shipment no.
func (s *Store) FindEmeaLiabilityShipmentByShipmentNo2(ctx context.Context, shipmentNo string) ([]EmeaLiabilityShipment, error) {
	const q = `SELECT shipment_no, liability_ref, voyage_ref, gross_amount, cargo_class, expiry_date
		FROM qnm.emea_liability_shipment WHERE shipment_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityShipmentByShipmentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityShipment
	for rows.Next() {
		var r EmeaLiabilityShipment
		if err := rows.Scan(&r.ShipmentNo, &r.LiabilityRef, &r.VoyageRef, &r.GrossAmount, &r.CargoClass, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityShipmentByExpiryDate returns every emea liability shipment matching the expiry date.
func (s *Store) FindEmeaLiabilityShipmentByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaLiabilityShipment, error) {
	const q = `SELECT shipment_no, liability_ref, voyage_ref, gross_amount, cargo_class, expiry_date
		FROM qnm.emea_liability_shipment WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityShipmentByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityShipment
	for rows.Next() {
		var r EmeaLiabilityShipment
		if err := rows.Scan(&r.ShipmentNo, &r.LiabilityRef, &r.VoyageRef, &r.GrossAmount, &r.CargoClass, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityShipmentWithinLimit2 extracts emea liability shipment for the quarter-end accrual.
func IsEmeaLiabilityShipmentWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityShipmentByGrossWeightKg returns every emea liability shipment matching the gross weight kg.
func (s *Store) FindEmeaLiabilityShipmentByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaLiabilityShipment, error) {
	const q = `SELECT shipment_no, liability_ref, voyage_ref, gross_amount, cargo_class, expiry_date
		FROM qnm.emea_liability_shipment WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityShipmentByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityShipment
	for rows.Next() {
		var r EmeaLiabilityShipment
		if err := rows.Scan(&r.ShipmentNo, &r.LiabilityRef, &r.VoyageRef, &r.GrossAmount, &r.CargoClass, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityShipmentWithinTolerance3 re-rates emea liability shipment when the vessel changes flag.
func IsEmeaLiabilityShipmentWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityShipmentByCargoClass2 returns every emea liability shipment matching the cargo class.
func (s *Store) FindEmeaLiabilityShipmentByCargoClass2(ctx context.Context, cargoClass string) ([]EmeaLiabilityShipment, error) {
	const q = `SELECT shipment_no, liability_ref, voyage_ref, gross_amount, cargo_class, expiry_date
		FROM qnm.emea_liability_shipment WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityShipmentByCargoClass2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityShipment
	for rows.Next() {
		var r EmeaLiabilityShipment
		if err := rows.Scan(&r.ShipmentNo, &r.LiabilityRef, &r.VoyageRef, &r.GrossAmount, &r.CargoClass, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityShipmentByLiabilityRef returns every emea liability shipment matching the liability ref.
func (s *Store) FindEmeaLiabilityShipmentByLiabilityRef(ctx context.Context, liabilityRef string) ([]EmeaLiabilityShipment, error) {
	const q = `SELECT shipment_no, liability_ref, voyage_ref, gross_amount, cargo_class, expiry_date
		FROM qnm.emea_liability_shipment WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityShipmentByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityShipment
	for rows.Next() {
		var r EmeaLiabilityShipment
		if err := rows.Scan(&r.ShipmentNo, &r.LiabilityRef, &r.VoyageRef, &r.GrossAmount, &r.CargoClass, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

