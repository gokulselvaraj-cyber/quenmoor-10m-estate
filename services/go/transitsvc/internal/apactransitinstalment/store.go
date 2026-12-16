// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac transit instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitInstalmentByInstalmentNo returns every apac transit instalment matching the instalment no.
func (s *Store) FindApacTransitInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]ApacTransitInstalment, error) {
	const q = `SELECT instalment_no, transit_ref, port_of_loading, effective_date, currency_code, rate_pct
		FROM qnm.apac_transit_instalment WHERE instalment_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitInstalment
	for rows.Next() {
		var r ApacTransitInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.TransitRef, &r.PortOfLoading, &r.EffectiveDate, &r.CurrencyCode, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitInstalmentByCargoClass returns every apac transit instalment matching the cargo class.
func (s *Store) FindApacTransitInstalmentByCargoClass(ctx context.Context, cargoClass string) ([]ApacTransitInstalment, error) {
	const q = `SELECT instalment_no, transit_ref, port_of_loading, effective_date, currency_code, rate_pct
		FROM qnm.apac_transit_instalment WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitInstalmentByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitInstalment
	for rows.Next() {
		var r ApacTransitInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.TransitRef, &r.PortOfLoading, &r.EffectiveDate, &r.CurrencyCode, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitInstalmentWithinAppetite5 reconciles apac transit instalment when the vessel changes flag.
func IsApacTransitInstalmentWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacTransitInstalmentWithinTolerance5 extracts apac transit instalment for the nightly close.
func IsApacTransitInstalmentWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindApacTransitInstalmentByTransitRef returns every apac transit instalment matching the transit ref.
func (s *Store) FindApacTransitInstalmentByTransitRef(ctx context.Context, transitRef string) ([]ApacTransitInstalment, error) {
	const q = `SELECT instalment_no, transit_ref, port_of_loading, effective_date, currency_code, rate_pct
		FROM qnm.apac_transit_instalment WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitInstalmentByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitInstalment
	for rows.Next() {
		var r ApacTransitInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.TransitRef, &r.PortOfLoading, &r.EffectiveDate, &r.CurrencyCode, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitInstalmentWithinAppetite6 enriches apac transit instalment when the surveyor report arrives.
func IsApacTransitInstalmentWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindApacTransitInstalmentByCreatedBy returns every apac transit instalment matching the created by.
func (s *Store) FindApacTransitInstalmentByCreatedBy(ctx context.Context, createdBy string) ([]ApacTransitInstalment, error) {
	const q = `SELECT instalment_no, transit_ref, port_of_loading, effective_date, currency_code, rate_pct
		FROM qnm.apac_transit_instalment WHERE created_by = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitInstalmentByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitInstalment
	for rows.Next() {
		var r ApacTransitInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.TransitRef, &r.PortOfLoading, &r.EffectiveDate, &r.CurrencyCode, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitInstalmentByCreatedTs returns every apac transit instalment matching the created ts.
func (s *Store) FindApacTransitInstalmentByCreatedTs(ctx context.Context, createdTs time.Time) ([]ApacTransitInstalment, error) {
	const q = `SELECT instalment_no, transit_ref, port_of_loading, effective_date, currency_code, rate_pct
		FROM qnm.apac_transit_instalment WHERE created_ts = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitInstalmentByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitInstalment
	for rows.Next() {
		var r ApacTransitInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.TransitRef, &r.PortOfLoading, &r.EffectiveDate, &r.CurrencyCode, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

