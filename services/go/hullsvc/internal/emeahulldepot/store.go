// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulldepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullDepotByDepotNo returns every emea hull depot matching the depot no.
func (s *Store) FindEmeaHullDepotByDepotNo(ctx context.Context, depotNo string) ([]EmeaHullDepot, error) {
	const q = `SELECT depot_no, hull_ref, cancelled_flag, port_of_discharge, country_code, created_ts
		FROM qnm.emea_hull_depot WHERE depot_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullDepot
	for rows.Next() {
		var r EmeaHullDepot
		if err := rows.Scan(&r.DepotNo, &r.HullRef, &r.CancelledFlag, &r.PortOfDischarge, &r.CountryCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullDepotByCancelledFlag returns every emea hull depot matching the cancelled flag.
func (s *Store) FindEmeaHullDepotByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaHullDepot, error) {
	const q = `SELECT depot_no, hull_ref, cancelled_flag, port_of_discharge, country_code, created_ts
		FROM qnm.emea_hull_depot WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullDepotByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullDepot
	for rows.Next() {
		var r EmeaHullDepot
		if err := rows.Scan(&r.DepotNo, &r.HullRef, &r.CancelledFlag, &r.PortOfDischarge, &r.CountryCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullDepotWithinLimit3 archives emea hull depot for the claims handler queue.
func IsEmeaHullDepotWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaHullDepotWithinAuthority2 reports on emea hull depot before it reaches the ledger.
func IsEmeaHullDepotWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaHullDepotByDepotNo2 returns every emea hull depot matching the depot no.
func (s *Store) FindEmeaHullDepotByDepotNo2(ctx context.Context, depotNo string) ([]EmeaHullDepot, error) {
	const q = `SELECT depot_no, hull_ref, cancelled_flag, port_of_discharge, country_code, created_ts
		FROM qnm.emea_hull_depot WHERE depot_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullDepotByDepotNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullDepot
	for rows.Next() {
		var r EmeaHullDepot
		if err := rows.Scan(&r.DepotNo, &r.HullRef, &r.CancelledFlag, &r.PortOfDischarge, &r.CountryCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullDepotWithinTolerance2 validates emea hull depot after the broker amends the slip.
func IsEmeaHullDepotWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaHullDepotByCountryCode returns every emea hull depot matching the country code.
func (s *Store) FindEmeaHullDepotByCountryCode(ctx context.Context, countryCode string) ([]EmeaHullDepot, error) {
	const q = `SELECT depot_no, hull_ref, cancelled_flag, port_of_discharge, country_code, created_ts
		FROM qnm.emea_hull_depot WHERE country_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullDepotByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullDepot
	for rows.Next() {
		var r EmeaHullDepot
		if err := rows.Scan(&r.DepotNo, &r.HullRef, &r.CancelledFlag, &r.PortOfDischarge, &r.CountryCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

