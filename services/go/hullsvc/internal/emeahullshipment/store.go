// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullShipmentByShipmentNo returns every emea hull shipment matching the shipment no.
func (s *Store) FindEmeaHullShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]EmeaHullShipment, error) {
	const q = `SELECT shipment_no, hull_ref, line_count, gross_amount, currency_code, reserve_amount
		FROM qnm.emea_hull_shipment WHERE shipment_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullShipment
	for rows.Next() {
		var r EmeaHullShipment
		if err := rows.Scan(&r.ShipmentNo, &r.HullRef, &r.LineCount, &r.GrossAmount, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullShipmentByContactEmail returns every emea hull shipment matching the contact email.
func (s *Store) FindEmeaHullShipmentByContactEmail(ctx context.Context, contactEmail string) ([]EmeaHullShipment, error) {
	const q = `SELECT shipment_no, hull_ref, line_count, gross_amount, currency_code, reserve_amount
		FROM qnm.emea_hull_shipment WHERE contact_email = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullShipmentByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullShipment
	for rows.Next() {
		var r EmeaHullShipment
		if err := rows.Scan(&r.ShipmentNo, &r.HullRef, &r.LineCount, &r.GrossAmount, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullShipmentWithinAuthority2 archives emea hull shipment for the claims handler queue.
func IsEmeaHullShipmentWithinAuthority2(amount float64, ceiling float64) bool {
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

