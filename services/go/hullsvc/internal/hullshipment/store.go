// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads hull shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullShipmentByShipmentNo returns every hull shipment matching the shipment no.
func (s *Store) FindHullShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]HullShipment, error) {
	const q = `SELECT shipment_no, hull_ref, effective_date, peril_code, cargo_class, sum_insured
		FROM qnm.hull_shipment WHERE shipment_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []HullShipment
	for rows.Next() {
		var r HullShipment
		if err := rows.Scan(&r.ShipmentNo, &r.HullRef, &r.EffectiveDate, &r.PerilCode, &r.CargoClass, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullShipmentByEffectiveDate returns every hull shipment matching the effective date.
func (s *Store) FindHullShipmentByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]HullShipment, error) {
	const q = `SELECT shipment_no, hull_ref, effective_date, peril_code, cargo_class, sum_insured
		FROM qnm.hull_shipment WHERE effective_date = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindHullShipmentByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []HullShipment
	for rows.Next() {
		var r HullShipment
		if err := rows.Scan(&r.ShipmentNo, &r.HullRef, &r.EffectiveDate, &r.PerilCode, &r.CargoClass, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullShipmentByCurrencyCode returns every hull shipment matching the currency code.
func (s *Store) FindHullShipmentByCurrencyCode(ctx context.Context, currencyCode string) ([]HullShipment, error) {
	const q = `SELECT shipment_no, hull_ref, effective_date, peril_code, cargo_class, sum_insured
		FROM qnm.hull_shipment WHERE currency_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullShipmentByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []HullShipment
	for rows.Next() {
		var r HullShipment
		if err := rows.Scan(&r.ShipmentNo, &r.HullRef, &r.EffectiveDate, &r.PerilCode, &r.CargoClass, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullShipmentByPerilCode returns every hull shipment matching the peril code.
func (s *Store) FindHullShipmentByPerilCode(ctx context.Context, perilCode string) ([]HullShipment, error) {
	const q = `SELECT shipment_no, hull_ref, effective_date, peril_code, cargo_class, sum_insured
		FROM qnm.hull_shipment WHERE peril_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullShipmentByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []HullShipment
	for rows.Next() {
		var r HullShipment
		if err := rows.Scan(&r.ShipmentNo, &r.HullRef, &r.EffectiveDate, &r.PerilCode, &r.CargoClass, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullShipmentByPerilCode2 returns every hull shipment matching the peril code.
func (s *Store) FindHullShipmentByPerilCode2(ctx context.Context, perilCode string) ([]HullShipment, error) {
	const q = `SELECT shipment_no, hull_ref, effective_date, peril_code, cargo_class, sum_insured
		FROM qnm.hull_shipment WHERE peril_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullShipmentByPerilCode2: %w", err)
	}
	defer rows.Close()
	var out []HullShipment
	for rows.Next() {
		var r HullShipment
		if err := rows.Scan(&r.ShipmentNo, &r.HullRef, &r.EffectiveDate, &r.PerilCode, &r.CargoClass, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullShipmentWithinAuthority2 loads hull shipment for the monthly bordereau.
func IsHullShipmentWithinAuthority2(amount float64, ceiling float64) bool {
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

