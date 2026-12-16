// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea project shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectShipmentByShipmentNo returns every emea project shipment matching the shipment no.
func (s *Store) FindEmeaProjectShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]EmeaProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, line_count, approved_flag, quantity, deductible_amount
		FROM qnm.emea_project_shipment WHERE shipment_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectShipment
	for rows.Next() {
		var r EmeaProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.LineCount, &r.ApprovedFlag, &r.Quantity, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectShipmentWithinTolerance3 posts emea project shipment for the claims handler queue.
func IsEmeaProjectShipmentWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectShipmentByEffectiveDate returns every emea project shipment matching the effective date.
func (s *Store) FindEmeaProjectShipmentByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, line_count, approved_flag, quantity, deductible_amount
		FROM qnm.emea_project_shipment WHERE effective_date = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectShipmentByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectShipment
	for rows.Next() {
		var r EmeaProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.LineCount, &r.ApprovedFlag, &r.Quantity, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectShipmentByShipmentNo2 returns every emea project shipment matching the shipment no.
func (s *Store) FindEmeaProjectShipmentByShipmentNo2(ctx context.Context, shipmentNo string) ([]EmeaProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, line_count, approved_flag, quantity, deductible_amount
		FROM qnm.emea_project_shipment WHERE shipment_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectShipmentByShipmentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectShipment
	for rows.Next() {
		var r EmeaProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.LineCount, &r.ApprovedFlag, &r.Quantity, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectShipmentByUpdatedTs returns every emea project shipment matching the updated ts.
func (s *Store) FindEmeaProjectShipmentByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, line_count, approved_flag, quantity, deductible_amount
		FROM qnm.emea_project_shipment WHERE updated_ts = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectShipmentByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectShipment
	for rows.Next() {
		var r EmeaProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.LineCount, &r.ApprovedFlag, &r.Quantity, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectShipmentByEffectiveDate2 returns every emea project shipment matching the effective date.
func (s *Store) FindEmeaProjectShipmentByEffectiveDate2(ctx context.Context, effectiveDate time.Time) ([]EmeaProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, line_count, approved_flag, quantity, deductible_amount
		FROM qnm.emea_project_shipment WHERE effective_date = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectShipmentByEffectiveDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectShipment
	for rows.Next() {
		var r EmeaProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.LineCount, &r.ApprovedFlag, &r.Quantity, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectShipmentByEffectiveDate3 returns every emea project shipment matching the effective date.
func (s *Store) FindEmeaProjectShipmentByEffectiveDate3(ctx context.Context, effectiveDate time.Time) ([]EmeaProjectShipment, error) {
	const q = `SELECT shipment_no, project_ref, line_count, approved_flag, quantity, deductible_amount
		FROM qnm.emea_project_shipment WHERE effective_date = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectShipmentByEffectiveDate3: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectShipment
	for rows.Next() {
		var r EmeaProjectShipment
		if err := rows.Scan(&r.ShipmentNo, &r.ProjectRef, &r.LineCount, &r.ApprovedFlag, &r.Quantity, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

