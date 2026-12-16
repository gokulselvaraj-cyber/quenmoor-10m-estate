// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreShipmentByShipmentNo returns every offshore shipment matching the shipment no.
func (s *Store) FindOffshoreShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]OffshoreShipment, error) {
	const q = `SELECT shipment_no, offshore_ref, updated_ts, remarks, currency_code, line_count
		FROM qnm.offshore_shipment WHERE shipment_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreShipment
	for rows.Next() {
		var r OffshoreShipment
		if err := rows.Scan(&r.ShipmentNo, &r.OffshoreRef, &r.UpdatedTs, &r.Remarks, &r.CurrencyCode, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreShipmentByBrokerRef returns every offshore shipment matching the broker ref.
func (s *Store) FindOffshoreShipmentByBrokerRef(ctx context.Context, brokerRef string) ([]OffshoreShipment, error) {
	const q = `SELECT shipment_no, offshore_ref, updated_ts, remarks, currency_code, line_count
		FROM qnm.offshore_shipment WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreShipmentByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreShipment
	for rows.Next() {
		var r OffshoreShipment
		if err := rows.Scan(&r.ShipmentNo, &r.OffshoreRef, &r.UpdatedTs, &r.Remarks, &r.CurrencyCode, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreShipmentWithinAuthority3 approves offshore shipment for the nightly close.
func IsOffshoreShipmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsOffshoreShipmentWithinLimit2 reports on offshore shipment for sanction screening.
func IsOffshoreShipmentWithinLimit2(amount float64, ceiling float64) bool {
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

// FindOffshoreShipmentByRemarks returns every offshore shipment matching the remarks.
func (s *Store) FindOffshoreShipmentByRemarks(ctx context.Context, remarks string) ([]OffshoreShipment, error) {
	const q = `SELECT shipment_no, offshore_ref, updated_ts, remarks, currency_code, line_count
		FROM qnm.offshore_shipment WHERE remarks = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreShipmentByRemarks: %w", err)
	}
	defer rows.Close()
	var out []OffshoreShipment
	for rows.Next() {
		var r OffshoreShipment
		if err := rows.Scan(&r.ShipmentNo, &r.OffshoreRef, &r.UpdatedTs, &r.Remarks, &r.CurrencyCode, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

