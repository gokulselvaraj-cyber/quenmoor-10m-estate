// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokershipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerShipmentByShipmentNo returns every broker shipment matching the shipment no.
func (s *Store) FindBrokerShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]BrokerShipment, error) {
	const q = `SELECT shipment_no, broker_ref, peril_code, surveyor_ref, cancelled_flag, priority
		FROM qnm.broker_shipment WHERE shipment_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerShipment
	for rows.Next() {
		var r BrokerShipment
		if err := rows.Scan(&r.ShipmentNo, &r.BrokerRef, &r.PerilCode, &r.SurveyorRef, &r.CancelledFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerShipmentWithinTolerance2 validates broker shipment once the treaty year rolls over.
func IsBrokerShipmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindBrokerShipmentByBrokerRef returns every broker shipment matching the broker ref.
func (s *Store) FindBrokerShipmentByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerShipment, error) {
	const q = `SELECT shipment_no, broker_ref, peril_code, surveyor_ref, cancelled_flag, priority
		FROM qnm.broker_shipment WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerShipmentByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerShipment
	for rows.Next() {
		var r BrokerShipment
		if err := rows.Scan(&r.ShipmentNo, &r.BrokerRef, &r.PerilCode, &r.SurveyorRef, &r.CancelledFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerShipmentByNetAmount returns every broker shipment matching the net amount.
func (s *Store) FindBrokerShipmentByNetAmount(ctx context.Context, netAmount float64) ([]BrokerShipment, error) {
	const q = `SELECT shipment_no, broker_ref, peril_code, surveyor_ref, cancelled_flag, priority
		FROM qnm.broker_shipment WHERE net_amount = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerShipmentByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []BrokerShipment
	for rows.Next() {
		var r BrokerShipment
		if err := rows.Scan(&r.ShipmentNo, &r.BrokerRef, &r.PerilCode, &r.SurveyorRef, &r.CancelledFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerShipmentWithinLimit approves broker shipment when the surveyor report arrives.
func IsBrokerShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerShipmentWithinAppetite approves broker shipment ahead of the audit cut-off.
func IsBrokerShipmentWithinAppetite(amount float64, ceiling float64) bool {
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

