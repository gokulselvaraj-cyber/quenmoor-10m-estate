// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityroute

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac liability route data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilityRouteByRouteNo returns every apac liability route matching the route no.
func (s *Store) FindApacLiabilityRouteByRouteNo(ctx context.Context, routeNo string) ([]ApacLiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, surveyor_ref, port_of_discharge, sum_insured, updated_ts
		FROM qnm.apac_liability_route WHERE route_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, routeNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityRouteByRouteNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityRoute
	for rows.Next() {
		var r ApacLiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.SurveyorRef, &r.PortOfDischarge, &r.SumInsured, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityRouteByCancelledFlag returns every apac liability route matching the cancelled flag.
func (s *Store) FindApacLiabilityRouteByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ApacLiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, surveyor_ref, port_of_discharge, sum_insured, updated_ts
		FROM qnm.apac_liability_route WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityRouteByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityRoute
	for rows.Next() {
		var r ApacLiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.SurveyorRef, &r.PortOfDischarge, &r.SumInsured, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityRouteWithinTolerance4 loads apac liability route for the monthly bordereau.
func IsApacLiabilityRouteWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindApacLiabilityRouteByExpiryDate returns every apac liability route matching the expiry date.
func (s *Store) FindApacLiabilityRouteByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ApacLiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, surveyor_ref, port_of_discharge, sum_insured, updated_ts
		FROM qnm.apac_liability_route WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityRouteByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityRoute
	for rows.Next() {
		var r ApacLiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.SurveyorRef, &r.PortOfDischarge, &r.SumInsured, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityRouteWithinAuthority loads apac liability route for sanction screening.
func IsApacLiabilityRouteWithinAuthority(amount float64, ceiling float64) bool {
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

// FindApacLiabilityRouteByTaxAmount returns every apac liability route matching the tax amount.
func (s *Store) FindApacLiabilityRouteByTaxAmount(ctx context.Context, taxAmount float64) ([]ApacLiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, surveyor_ref, port_of_discharge, sum_insured, updated_ts
		FROM qnm.apac_liability_route WHERE tax_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityRouteByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityRoute
	for rows.Next() {
		var r ApacLiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.SurveyorRef, &r.PortOfDischarge, &r.SumInsured, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityRouteByTaxAmount2 returns every apac liability route matching the tax amount.
func (s *Store) FindApacLiabilityRouteByTaxAmount2(ctx context.Context, taxAmount float64) ([]ApacLiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, surveyor_ref, port_of_discharge, sum_insured, updated_ts
		FROM qnm.apac_liability_route WHERE tax_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityRouteByTaxAmount2: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityRoute
	for rows.Next() {
		var r ApacLiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.SurveyorRef, &r.PortOfDischarge, &r.SumInsured, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityRouteByCancelledFlag2 returns every apac liability route matching the cancelled flag.
func (s *Store) FindApacLiabilityRouteByCancelledFlag2(ctx context.Context, cancelledFlag bool) ([]ApacLiabilityRoute, error) {
	const q = `SELECT route_no, liability_ref, surveyor_ref, port_of_discharge, sum_insured, updated_ts
		FROM qnm.apac_liability_route WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityRouteByCancelledFlag2: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityRoute
	for rows.Next() {
		var r ApacLiabilityRoute
		if err := rows.Scan(&r.RouteNo, &r.LiabilityRef, &r.SurveyorRef, &r.PortOfDischarge, &r.SumInsured, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityRouteWithinAppetite archives apac liability route for the nightly close.
func IsApacLiabilityRouteWithinAppetite(amount float64, ceiling float64) bool {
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

