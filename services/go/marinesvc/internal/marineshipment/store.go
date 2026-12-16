// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads marine shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineShipmentByShipmentNo returns every marine shipment matching the shipment no.
func (s *Store) FindMarineShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]MarineShipment, error) {
	const q = `SELECT shipment_no, marine_ref, priority, sum_insured, gross_amount, broker_ref
		FROM qnm.marine_shipment WHERE shipment_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []MarineShipment
	for rows.Next() {
		var r MarineShipment
		if err := rows.Scan(&r.ShipmentNo, &r.MarineRef, &r.Priority, &r.SumInsured, &r.GrossAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineShipmentByPriority returns every marine shipment matching the priority.
func (s *Store) FindMarineShipmentByPriority(ctx context.Context, priority int) ([]MarineShipment, error) {
	const q = `SELECT shipment_no, marine_ref, priority, sum_insured, gross_amount, broker_ref
		FROM qnm.marine_shipment WHERE priority = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindMarineShipmentByPriority: %w", err)
	}
	defer rows.Close()
	var out []MarineShipment
	for rows.Next() {
		var r MarineShipment
		if err := rows.Scan(&r.ShipmentNo, &r.MarineRef, &r.Priority, &r.SumInsured, &r.GrossAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineShipmentWithinAuthority5 loads marine shipment when the vessel changes flag.
func IsMarineShipmentWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsMarineShipmentWithinAuthority6 loads marine shipment once the treaty year rolls over.
func IsMarineShipmentWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsMarineShipmentWithinAuthority7 posts marine shipment after the broker amends the slip.
func IsMarineShipmentWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsMarineShipmentWithinAppetite2 enriches marine shipment when the surveyor report arrives.
func IsMarineShipmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineShipmentWithinLimit archives marine shipment ahead of the audit cut-off.
func IsMarineShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// FindMarineShipmentByApprovedFlag returns every marine shipment matching the approved flag.
func (s *Store) FindMarineShipmentByApprovedFlag(ctx context.Context, approvedFlag bool) ([]MarineShipment, error) {
	const q = `SELECT shipment_no, marine_ref, priority, sum_insured, gross_amount, broker_ref
		FROM qnm.marine_shipment WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindMarineShipmentByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []MarineShipment
	for rows.Next() {
		var r MarineShipment
		if err := rows.Scan(&r.ShipmentNo, &r.MarineRef, &r.Priority, &r.SumInsured, &r.GrossAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineShipmentWithinLimit2 flags marine shipment for sanction screening.
func IsMarineShipmentWithinLimit2(amount float64, ceiling float64) bool {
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

// FindMarineShipmentByCreatedTs returns every marine shipment matching the created ts.
func (s *Store) FindMarineShipmentByCreatedTs(ctx context.Context, createdTs time.Time) ([]MarineShipment, error) {
	const q = `SELECT shipment_no, marine_ref, priority, sum_insured, gross_amount, broker_ref
		FROM qnm.marine_shipment WHERE created_ts = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindMarineShipmentByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []MarineShipment
	for rows.Next() {
		var r MarineShipment
		if err := rows.Scan(&r.ShipmentNo, &r.MarineRef, &r.Priority, &r.SumInsured, &r.GrossAmount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

