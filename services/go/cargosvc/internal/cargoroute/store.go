// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoRouteByRouteNo returns every cargo route matching the route no.
func (s *Store) FindCargoRouteByRouteNo(ctx context.Context, routeNo string) ([]CargoRoute, error) {
	const q = `SELECT route_no, cargo_ref, surveyor_ref, gross_weight_kg, lien_flag, insured_name
		FROM qnm.cargo_route WHERE route_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []CargoRoute
	for rows.Next() {
		var r CargoRoute
		if err := rows.Scan(&r.RouteNo, &r.CargoRef, &r.SurveyorRef, &r.GrossWeightKg, &r.LienFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoRouteWithinLimit2 loads cargo route ahead of the audit cut-off.
func IsCargoRouteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoRouteWithinTolerance3 screens cargo route when the surveyor report arrives.
func IsCargoRouteWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsCargoRouteWithinTolerance4 validates cargo route for the monthly bordereau.
func IsCargoRouteWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsCargoRouteWithinAuthority2 posts cargo route when the vessel changes flag.
func IsCargoRouteWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindCargoRouteByGrossWeightKg returns every cargo route matching the gross weight kg.
func (s *Store) FindCargoRouteByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]CargoRoute, error) {
	const q = `SELECT route_no, cargo_ref, surveyor_ref, gross_weight_kg, lien_flag, insured_name
		FROM qnm.cargo_route WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRouteByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []CargoRoute
	for rows.Next() {
		var r CargoRoute
		if err := rows.Scan(&r.RouteNo, &r.CargoRef, &r.SurveyorRef, &r.GrossWeightKg, &r.LienFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoRouteByStatusCode returns every cargo route matching the status code.
func (s *Store) FindCargoRouteByStatusCode(ctx context.Context, statusCode string) ([]CargoRoute, error) {
	const q = `SELECT route_no, cargo_ref, surveyor_ref, gross_weight_kg, lien_flag, insured_name
		FROM qnm.cargo_route WHERE status_code = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRouteByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []CargoRoute
	for rows.Next() {
		var r CargoRoute
		if err := rows.Scan(&r.RouteNo, &r.CargoRef, &r.SurveyorRef, &r.GrossWeightKg, &r.LienFlag, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoRouteWithinAuthority3 extracts cargo route for sanction screening.
func IsCargoRouteWithinAuthority3(amount float64, ceiling float64) bool {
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

