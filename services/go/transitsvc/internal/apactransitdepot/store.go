// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitdepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac transit depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitDepotByDepotNo returns every apac transit depot matching the depot no.
func (s *Store) FindApacTransitDepotByDepotNo(ctx context.Context, depotNo string) ([]ApacTransitDepot, error) {
	const q = `SELECT depot_no, transit_ref, voyage_ref, country_code, effective_date, port_of_loading
		FROM qnm.apac_transit_depot WHERE depot_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitDepot
	for rows.Next() {
		var r ApacTransitDepot
		if err := rows.Scan(&r.DepotNo, &r.TransitRef, &r.VoyageRef, &r.CountryCode, &r.EffectiveDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitDepotWithinAppetite5 reverses apac transit depot once the treaty year rolls over.
func IsApacTransitDepotWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacTransitDepotWithinTolerance2 reverses apac transit depot for the claims handler queue.
func IsApacTransitDepotWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindApacTransitDepotByStatusCode returns every apac transit depot matching the status code.
func (s *Store) FindApacTransitDepotByStatusCode(ctx context.Context, statusCode string) ([]ApacTransitDepot, error) {
	const q = `SELECT depot_no, transit_ref, voyage_ref, country_code, effective_date, port_of_loading
		FROM qnm.apac_transit_depot WHERE status_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitDepotByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitDepot
	for rows.Next() {
		var r ApacTransitDepot
		if err := rows.Scan(&r.DepotNo, &r.TransitRef, &r.VoyageRef, &r.CountryCode, &r.EffectiveDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitDepotWithinTolerance3 recalculates apac transit depot before it reaches the ledger.
func IsApacTransitDepotWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindApacTransitDepotByEffectiveDate returns every apac transit depot matching the effective date.
func (s *Store) FindApacTransitDepotByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ApacTransitDepot, error) {
	const q = `SELECT depot_no, transit_ref, voyage_ref, country_code, effective_date, port_of_loading
		FROM qnm.apac_transit_depot WHERE effective_date = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitDepotByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitDepot
	for rows.Next() {
		var r ApacTransitDepot
		if err := rows.Scan(&r.DepotNo, &r.TransitRef, &r.VoyageRef, &r.CountryCode, &r.EffectiveDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

