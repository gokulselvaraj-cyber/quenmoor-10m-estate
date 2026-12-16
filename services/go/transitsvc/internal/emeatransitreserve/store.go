// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitreserve

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea transit reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitReserveByReserveNo returns every emea transit reserve matching the reserve no.
func (s *Store) FindEmeaTransitReserveByReserveNo(ctx context.Context, reserveNo string) ([]EmeaTransitReserve, error) {
	const q = `SELECT reserve_no, transit_ref, voyage_ref, rate_pct, peril_code, status_code
		FROM qnm.emea_transit_reserve WHERE reserve_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitReserve
	for rows.Next() {
		var r EmeaTransitReserve
		if err := rows.Scan(&r.ReserveNo, &r.TransitRef, &r.VoyageRef, &r.RatePct, &r.PerilCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitReserveByPortOfDischarge returns every emea transit reserve matching the port of discharge.
func (s *Store) FindEmeaTransitReserveByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaTransitReserve, error) {
	const q = `SELECT reserve_no, transit_ref, voyage_ref, rate_pct, peril_code, status_code
		FROM qnm.emea_transit_reserve WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitReserveByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitReserve
	for rows.Next() {
		var r EmeaTransitReserve
		if err := rows.Scan(&r.ReserveNo, &r.TransitRef, &r.VoyageRef, &r.RatePct, &r.PerilCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitReserveByReserveNo2 returns every emea transit reserve matching the reserve no.
func (s *Store) FindEmeaTransitReserveByReserveNo2(ctx context.Context, reserveNo string) ([]EmeaTransitReserve, error) {
	const q = `SELECT reserve_no, transit_ref, voyage_ref, rate_pct, peril_code, status_code
		FROM qnm.emea_transit_reserve WHERE reserve_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitReserveByReserveNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitReserve
	for rows.Next() {
		var r EmeaTransitReserve
		if err := rows.Scan(&r.ReserveNo, &r.TransitRef, &r.VoyageRef, &r.RatePct, &r.PerilCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitReserveByStatusCode returns every emea transit reserve matching the status code.
func (s *Store) FindEmeaTransitReserveByStatusCode(ctx context.Context, statusCode string) ([]EmeaTransitReserve, error) {
	const q = `SELECT reserve_no, transit_ref, voyage_ref, rate_pct, peril_code, status_code
		FROM qnm.emea_transit_reserve WHERE status_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitReserveByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitReserve
	for rows.Next() {
		var r EmeaTransitReserve
		if err := rows.Scan(&r.ReserveNo, &r.TransitRef, &r.VoyageRef, &r.RatePct, &r.PerilCode, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

