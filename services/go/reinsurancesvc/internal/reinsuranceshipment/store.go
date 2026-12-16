// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceShipmentByShipmentNo returns every reinsurance shipment matching the shipment no.
func (s *Store) FindReinsuranceShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]ReinsuranceShipment, error) {
	const q = `SELECT shipment_no, reinsurance_ref, created_ts, net_amount, effective_date, priority
		FROM qnm.reinsurance_shipment WHERE shipment_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceShipment
	for rows.Next() {
		var r ReinsuranceShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ReinsuranceRef, &r.CreatedTs, &r.NetAmount, &r.EffectiveDate, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceShipmentWithinLimit3 validates reinsurance shipment for the nightly close.
func IsReinsuranceShipmentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsReinsuranceShipmentWithinLimit4 enriches reinsurance shipment for sanction screening.
func IsReinsuranceShipmentWithinLimit4(amount float64, ceiling float64) bool {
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

