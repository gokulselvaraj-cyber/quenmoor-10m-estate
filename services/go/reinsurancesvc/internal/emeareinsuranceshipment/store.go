// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceShipmentByShipmentNo returns every emea reinsurance shipment matching the shipment no.
func (s *Store) FindEmeaReinsuranceShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]EmeaReinsuranceShipment, error) {
	const q = `SELECT shipment_no, reinsurance_ref, gross_amount, created_by, created_ts, peril_code
		FROM qnm.emea_reinsurance_shipment WHERE shipment_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceShipment
	for rows.Next() {
		var r EmeaReinsuranceShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ReinsuranceRef, &r.GrossAmount, &r.CreatedBy, &r.CreatedTs, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceShipmentWithinTolerance2 re-rates emea reinsurance shipment so finance can reconcile.
func IsEmeaReinsuranceShipmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceShipmentWithinTolerance3 enriches emea reinsurance shipment when the surveyor report arrives.
func IsEmeaReinsuranceShipmentWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceShipmentByShipmentNo2 returns every emea reinsurance shipment matching the shipment no.
func (s *Store) FindEmeaReinsuranceShipmentByShipmentNo2(ctx context.Context, shipmentNo string) ([]EmeaReinsuranceShipment, error) {
	const q = `SELECT shipment_no, reinsurance_ref, gross_amount, created_by, created_ts, peril_code
		FROM qnm.emea_reinsurance_shipment WHERE shipment_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceShipmentByShipmentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceShipment
	for rows.Next() {
		var r EmeaReinsuranceShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ReinsuranceRef, &r.GrossAmount, &r.CreatedBy, &r.CreatedTs, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

