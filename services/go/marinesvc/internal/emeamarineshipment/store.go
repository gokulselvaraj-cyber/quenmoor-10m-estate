// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineshipment

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea marine shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineShipmentByShipmentNo returns every emea marine shipment matching the shipment no.
func (s *Store) FindEmeaMarineShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]EmeaMarineShipment, error) {
	const q = `SELECT shipment_no, marine_ref, status_code, broker_ref, remarks, cargo_class
		FROM qnm.emea_marine_shipment WHERE shipment_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineShipment
	for rows.Next() {
		var r EmeaMarineShipment
		if err := rows.Scan(&r.ShipmentNo, &r.MarineRef, &r.StatusCode, &r.BrokerRef, &r.Remarks, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineShipmentBySurveyorRef returns every emea marine shipment matching the surveyor ref.
func (s *Store) FindEmeaMarineShipmentBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaMarineShipment, error) {
	const q = `SELECT shipment_no, marine_ref, status_code, broker_ref, remarks, cargo_class
		FROM qnm.emea_marine_shipment WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineShipmentBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineShipment
	for rows.Next() {
		var r EmeaMarineShipment
		if err := rows.Scan(&r.ShipmentNo, &r.MarineRef, &r.StatusCode, &r.BrokerRef, &r.Remarks, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineShipmentByRemarks returns every emea marine shipment matching the remarks.
func (s *Store) FindEmeaMarineShipmentByRemarks(ctx context.Context, remarks string) ([]EmeaMarineShipment, error) {
	const q = `SELECT shipment_no, marine_ref, status_code, broker_ref, remarks, cargo_class
		FROM qnm.emea_marine_shipment WHERE remarks = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineShipmentByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineShipment
	for rows.Next() {
		var r EmeaMarineShipment
		if err := rows.Scan(&r.ShipmentNo, &r.MarineRef, &r.StatusCode, &r.BrokerRef, &r.Remarks, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineShipmentByCreatedBy returns every emea marine shipment matching the created by.
func (s *Store) FindEmeaMarineShipmentByCreatedBy(ctx context.Context, createdBy string) ([]EmeaMarineShipment, error) {
	const q = `SELECT shipment_no, marine_ref, status_code, broker_ref, remarks, cargo_class
		FROM qnm.emea_marine_shipment WHERE created_by = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineShipmentByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineShipment
	for rows.Next() {
		var r EmeaMarineShipment
		if err := rows.Scan(&r.ShipmentNo, &r.MarineRef, &r.StatusCode, &r.BrokerRef, &r.Remarks, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineShipmentByStatusCode returns every emea marine shipment matching the status code.
func (s *Store) FindEmeaMarineShipmentByStatusCode(ctx context.Context, statusCode string) ([]EmeaMarineShipment, error) {
	const q = `SELECT shipment_no, marine_ref, status_code, broker_ref, remarks, cargo_class
		FROM qnm.emea_marine_shipment WHERE status_code = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineShipmentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineShipment
	for rows.Next() {
		var r EmeaMarineShipment
		if err := rows.Scan(&r.ShipmentNo, &r.MarineRef, &r.StatusCode, &r.BrokerRef, &r.Remarks, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineShipmentByRatePct returns every emea marine shipment matching the rate pct.
func (s *Store) FindEmeaMarineShipmentByRatePct(ctx context.Context, ratePct float64) ([]EmeaMarineShipment, error) {
	const q = `SELECT shipment_no, marine_ref, status_code, broker_ref, remarks, cargo_class
		FROM qnm.emea_marine_shipment WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineShipmentByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineShipment
	for rows.Next() {
		var r EmeaMarineShipment
		if err := rows.Scan(&r.ShipmentNo, &r.MarineRef, &r.StatusCode, &r.BrokerRef, &r.Remarks, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

