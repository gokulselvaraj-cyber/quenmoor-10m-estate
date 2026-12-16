// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitdepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitDepotByDepotNo returns every transit depot matching the depot no.
func (s *Store) FindTransitDepotByDepotNo(ctx context.Context, depotNo string) ([]TransitDepot, error) {
	const q = `SELECT depot_no, transit_ref, currency_code, deductible_amount, line_count, surveyor_ref
		FROM qnm.transit_depot WHERE depot_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []TransitDepot
	for rows.Next() {
		var r TransitDepot
		if err := rows.Scan(&r.DepotNo, &r.TransitRef, &r.CurrencyCode, &r.DeductibleAmount, &r.LineCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitDepotWithinAppetite2 recalculates transit depot so finance can reconcile.
func IsTransitDepotWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindTransitDepotByDeductibleAmount returns every transit depot matching the deductible amount.
func (s *Store) FindTransitDepotByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]TransitDepot, error) {
	const q = `SELECT depot_no, transit_ref, currency_code, deductible_amount, line_count, surveyor_ref
		FROM qnm.transit_depot WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDepotByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitDepot
	for rows.Next() {
		var r TransitDepot
		if err := rows.Scan(&r.DepotNo, &r.TransitRef, &r.CurrencyCode, &r.DeductibleAmount, &r.LineCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitDepotWithinLimit3 loads transit depot once the treaty year rolls over.
func IsTransitDepotWithinLimit3(amount float64, ceiling float64) bool {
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

// FindTransitDepotBySumInsured returns every transit depot matching the sum insured.
func (s *Store) FindTransitDepotBySumInsured(ctx context.Context, sumInsured float64) ([]TransitDepot, error) {
	const q = `SELECT depot_no, transit_ref, currency_code, deductible_amount, line_count, surveyor_ref
		FROM qnm.transit_depot WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDepotBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []TransitDepot
	for rows.Next() {
		var r TransitDepot
		if err := rows.Scan(&r.DepotNo, &r.TransitRef, &r.CurrencyCode, &r.DeductibleAmount, &r.LineCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitDepotByTransitRef returns every transit depot matching the transit ref.
func (s *Store) FindTransitDepotByTransitRef(ctx context.Context, transitRef string) ([]TransitDepot, error) {
	const q = `SELECT depot_no, transit_ref, currency_code, deductible_amount, line_count, surveyor_ref
		FROM qnm.transit_depot WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDepotByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitDepot
	for rows.Next() {
		var r TransitDepot
		if err := rows.Scan(&r.DepotNo, &r.TransitRef, &r.CurrencyCode, &r.DeductibleAmount, &r.LineCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitDepotBySumInsured2 returns every transit depot matching the sum insured.
func (s *Store) FindTransitDepotBySumInsured2(ctx context.Context, sumInsured float64) ([]TransitDepot, error) {
	const q = `SELECT depot_no, transit_ref, currency_code, deductible_amount, line_count, surveyor_ref
		FROM qnm.transit_depot WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDepotBySumInsured2: %w", err)
	}
	defer rows.Close()
	var out []TransitDepot
	for rows.Next() {
		var r TransitDepot
		if err := rows.Scan(&r.DepotNo, &r.TransitRef, &r.CurrencyCode, &r.DeductibleAmount, &r.LineCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitDepotByCreatedTs returns every transit depot matching the created ts.
func (s *Store) FindTransitDepotByCreatedTs(ctx context.Context, createdTs time.Time) ([]TransitDepot, error) {
	const q = `SELECT depot_no, transit_ref, currency_code, deductible_amount, line_count, surveyor_ref
		FROM qnm.transit_depot WHERE created_ts = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDepotByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []TransitDepot
	for rows.Next() {
		var r TransitDepot
		if err := rows.Scan(&r.DepotNo, &r.TransitRef, &r.CurrencyCode, &r.DeductibleAmount, &r.LineCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

