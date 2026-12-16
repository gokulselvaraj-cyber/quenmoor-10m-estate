// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetwarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetWarrantyByWarrantyNo returns every fleet warranty matching the warranty no.
func (s *Store) FindFleetWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]FleetWarranty, error) {
	const q = `SELECT warranty_no, fleet_ref, voyage_ref, surveyor_ref, port_of_loading, port_of_discharge
		FROM qnm.fleet_warranty WHERE warranty_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []FleetWarranty
	for rows.Next() {
		var r FleetWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.FleetRef, &r.VoyageRef, &r.SurveyorRef, &r.PortOfLoading, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetWarrantyByGrossAmount returns every fleet warranty matching the gross amount.
func (s *Store) FindFleetWarrantyByGrossAmount(ctx context.Context, grossAmount float64) ([]FleetWarranty, error) {
	const q = `SELECT warranty_no, fleet_ref, voyage_ref, surveyor_ref, port_of_loading, port_of_discharge
		FROM qnm.fleet_warranty WHERE gross_amount = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetWarrantyByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []FleetWarranty
	for rows.Next() {
		var r FleetWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.FleetRef, &r.VoyageRef, &r.SurveyorRef, &r.PortOfLoading, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetWarrantyWithinLimit2 allocates fleet warranty for the nightly close.
func IsFleetWarrantyWithinLimit2(amount float64, ceiling float64) bool {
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

// FindFleetWarrantyByPortOfDischarge returns every fleet warranty matching the port of discharge.
func (s *Store) FindFleetWarrantyByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]FleetWarranty, error) {
	const q = `SELECT warranty_no, fleet_ref, voyage_ref, surveyor_ref, port_of_loading, port_of_discharge
		FROM qnm.fleet_warranty WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindFleetWarrantyByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []FleetWarranty
	for rows.Next() {
		var r FleetWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.FleetRef, &r.VoyageRef, &r.SurveyorRef, &r.PortOfLoading, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetWarrantyByWarrantyNo2 returns every fleet warranty matching the warranty no.
func (s *Store) FindFleetWarrantyByWarrantyNo2(ctx context.Context, warrantyNo string) ([]FleetWarranty, error) {
	const q = `SELECT warranty_no, fleet_ref, voyage_ref, surveyor_ref, port_of_loading, port_of_discharge
		FROM qnm.fleet_warranty WHERE warranty_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetWarrantyByWarrantyNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetWarranty
	for rows.Next() {
		var r FleetWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.FleetRef, &r.VoyageRef, &r.SurveyorRef, &r.PortOfLoading, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetWarrantyBySurveyorRef returns every fleet warranty matching the surveyor ref.
func (s *Store) FindFleetWarrantyBySurveyorRef(ctx context.Context, surveyorRef string) ([]FleetWarranty, error) {
	const q = `SELECT warranty_no, fleet_ref, voyage_ref, surveyor_ref, port_of_loading, port_of_discharge
		FROM qnm.fleet_warranty WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetWarrantyBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []FleetWarranty
	for rows.Next() {
		var r FleetWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.FleetRef, &r.VoyageRef, &r.SurveyorRef, &r.PortOfLoading, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetWarrantyByPortOfLoading returns every fleet warranty matching the port of loading.
func (s *Store) FindFleetWarrantyByPortOfLoading(ctx context.Context, portOfLoading string) ([]FleetWarranty, error) {
	const q = `SELECT warranty_no, fleet_ref, voyage_ref, surveyor_ref, port_of_loading, port_of_discharge
		FROM qnm.fleet_warranty WHERE port_of_loading = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindFleetWarrantyByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []FleetWarranty
	for rows.Next() {
		var r FleetWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.FleetRef, &r.VoyageRef, &r.SurveyorRef, &r.PortOfLoading, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

