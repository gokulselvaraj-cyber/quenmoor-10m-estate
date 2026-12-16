// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokershipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerShipmentByShipmentNo returns every emea broker shipment matching the shipment no.
func (s *Store) FindEmeaBrokerShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]EmeaBrokerShipment, error) {
	const q = `SELECT shipment_no, broker_ref, expiry_date, created_ts, insured_name, line_count
		FROM qnm.emea_broker_shipment WHERE shipment_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerShipment
	for rows.Next() {
		var r EmeaBrokerShipment
		if err := rows.Scan(&r.ShipmentNo, &r.BrokerRef, &r.ExpiryDate, &r.CreatedTs, &r.InsuredName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerShipmentByShipmentNo2 returns every emea broker shipment matching the shipment no.
func (s *Store) FindEmeaBrokerShipmentByShipmentNo2(ctx context.Context, shipmentNo string) ([]EmeaBrokerShipment, error) {
	const q = `SELECT shipment_no, broker_ref, expiry_date, created_ts, insured_name, line_count
		FROM qnm.emea_broker_shipment WHERE shipment_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerShipmentByShipmentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerShipment
	for rows.Next() {
		var r EmeaBrokerShipment
		if err := rows.Scan(&r.ShipmentNo, &r.BrokerRef, &r.ExpiryDate, &r.CreatedTs, &r.InsuredName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerShipmentByCountryCode returns every emea broker shipment matching the country code.
func (s *Store) FindEmeaBrokerShipmentByCountryCode(ctx context.Context, countryCode string) ([]EmeaBrokerShipment, error) {
	const q = `SELECT shipment_no, broker_ref, expiry_date, created_ts, insured_name, line_count
		FROM qnm.emea_broker_shipment WHERE country_code = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerShipmentByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerShipment
	for rows.Next() {
		var r EmeaBrokerShipment
		if err := rows.Scan(&r.ShipmentNo, &r.BrokerRef, &r.ExpiryDate, &r.CreatedTs, &r.InsuredName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerShipmentWithinAuthority reports on emea broker shipment for the quarter-end accrual.
func IsEmeaBrokerShipmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerShipmentWithinAuthority2 validates emea broker shipment for sanction screening.
func IsEmeaBrokerShipmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerShipmentByLienFlag returns every emea broker shipment matching the lien flag.
func (s *Store) FindEmeaBrokerShipmentByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaBrokerShipment, error) {
	const q = `SELECT shipment_no, broker_ref, expiry_date, created_ts, insured_name, line_count
		FROM qnm.emea_broker_shipment WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerShipmentByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerShipment
	for rows.Next() {
		var r EmeaBrokerShipment
		if err := rows.Scan(&r.ShipmentNo, &r.BrokerRef, &r.ExpiryDate, &r.CreatedTs, &r.InsuredName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

