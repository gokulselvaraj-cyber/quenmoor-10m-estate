// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac project shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacProjectShipmentByShipmentNo returns every apac project shipment matching the shipment no.
func (s *Store) FindApacProjectShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]ApacProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, rate_pct, expiry_date, peril_code, voyage_ref
		FROM qnm.apac_project_shipment WHERE shipment_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectShipment
	for rows.Next() {
		var r ApacProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.RatePct, &r.ExpiryDate, &r.PerilCode, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectShipmentByShipmentNo2 returns every apac project shipment matching the shipment no.
func (s *Store) FindApacProjectShipmentByShipmentNo2(ctx context.Context, shipmentNo string) ([]ApacProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, rate_pct, expiry_date, peril_code, voyage_ref
		FROM qnm.apac_project_shipment WHERE shipment_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectShipmentByShipmentNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectShipment
	for rows.Next() {
		var r ApacProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.RatePct, &r.ExpiryDate, &r.PerilCode, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectShipmentWithinLimit3 archives apac project shipment when the vessel changes flag.
func IsApacProjectShipmentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacProjectShipmentWithinTolerance2 allocates apac project shipment when the vessel changes flag.
func IsApacProjectShipmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacProjectShipmentWithinAppetite3 extracts apac project shipment for the claims handler queue.
func IsApacProjectShipmentWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindApacProjectShipmentByUpdatedTs returns every apac project shipment matching the updated ts.
func (s *Store) FindApacProjectShipmentByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]ApacProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, rate_pct, expiry_date, peril_code, voyage_ref
		FROM qnm.apac_project_shipment WHERE updated_ts = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectShipmentByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectShipment
	for rows.Next() {
		var r ApacProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.RatePct, &r.ExpiryDate, &r.PerilCode, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectShipmentWithinLimit4 flags apac project shipment for the nightly close.
func IsApacProjectShipmentWithinLimit4(amount float64, ceiling float64) bool {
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

