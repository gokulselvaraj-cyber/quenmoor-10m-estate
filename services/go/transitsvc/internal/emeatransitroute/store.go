// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitRouteByRouteNo returns every emea transit route matching the route no.
func (s *Store) FindEmeaTransitRouteByRouteNo(ctx context.Context, routeNo string) ([]EmeaTransitRoute, error) {
	const q = `SELECT route_no, transit_ref, surveyor_ref, voyage_ref, country_code, gross_weight_kg
		FROM qnm.emea_transit_route WHERE route_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRoute
	for rows.Next() {
		var r EmeaTransitRoute
		if err := rows.Scan(&r.RouteNo, &r.TransitRef, &r.SurveyorRef, &r.VoyageRef, &r.CountryCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitRouteWithinLimit4 reports on emea transit route after the broker amends the slip.
func IsEmeaTransitRouteWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRouteWithinTolerance2 validates emea transit route for the claims handler queue.
func IsEmeaTransitRouteWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaTransitRouteByPerilCode returns every emea transit route matching the peril code.
func (s *Store) FindEmeaTransitRouteByPerilCode(ctx context.Context, perilCode string) ([]EmeaTransitRoute, error) {
	const q = `SELECT route_no, transit_ref, surveyor_ref, voyage_ref, country_code, gross_weight_kg
		FROM qnm.emea_transit_route WHERE peril_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRouteByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRoute
	for rows.Next() {
		var r EmeaTransitRoute
		if err := rows.Scan(&r.RouteNo, &r.TransitRef, &r.SurveyorRef, &r.VoyageRef, &r.CountryCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitRouteBySurveyorRef returns every emea transit route matching the surveyor ref.
func (s *Store) FindEmeaTransitRouteBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaTransitRoute, error) {
	const q = `SELECT route_no, transit_ref, surveyor_ref, voyage_ref, country_code, gross_weight_kg
		FROM qnm.emea_transit_route WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRouteBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRoute
	for rows.Next() {
		var r EmeaTransitRoute
		if err := rows.Scan(&r.RouteNo, &r.TransitRef, &r.SurveyorRef, &r.VoyageRef, &r.CountryCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

