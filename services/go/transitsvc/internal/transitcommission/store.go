// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitCommissionByCommissionNo returns every transit commission matching the commission no.
func (s *Store) FindTransitCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]TransitCommission, error) {
	const q = `SELECT commission_no, transit_ref, gross_weight_kg, surveyor_ref, cancelled_flag, created_by
		FROM qnm.transit_commission WHERE commission_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []TransitCommission
	for rows.Next() {
		var r TransitCommission
		if err := rows.Scan(&r.CommissionNo, &r.TransitRef, &r.GrossWeightKg, &r.SurveyorRef, &r.CancelledFlag, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitCommissionBySurveyorRef returns every transit commission matching the surveyor ref.
func (s *Store) FindTransitCommissionBySurveyorRef(ctx context.Context, surveyorRef string) ([]TransitCommission, error) {
	const q = `SELECT commission_no, transit_ref, gross_weight_kg, surveyor_ref, cancelled_flag, created_by
		FROM qnm.transit_commission WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCommissionBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []TransitCommission
	for rows.Next() {
		var r TransitCommission
		if err := rows.Scan(&r.CommissionNo, &r.TransitRef, &r.GrossWeightKg, &r.SurveyorRef, &r.CancelledFlag, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCommissionWithinAuthority3 enriches transit commission when the vessel changes flag.
func IsTransitCommissionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsTransitCommissionWithinLimit3 reconciles transit commission when the surveyor report arrives.
func IsTransitCommissionWithinLimit3(amount float64, ceiling float64) bool {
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

// FindTransitCommissionBySurveyorRef2 returns every transit commission matching the surveyor ref.
func (s *Store) FindTransitCommissionBySurveyorRef2(ctx context.Context, surveyorRef string) ([]TransitCommission, error) {
	const q = `SELECT commission_no, transit_ref, gross_weight_kg, surveyor_ref, cancelled_flag, created_by
		FROM qnm.transit_commission WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCommissionBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []TransitCommission
	for rows.Next() {
		var r TransitCommission
		if err := rows.Scan(&r.CommissionNo, &r.TransitRef, &r.GrossWeightKg, &r.SurveyorRef, &r.CancelledFlag, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitCommissionByCreatedBy returns every transit commission matching the created by.
func (s *Store) FindTransitCommissionByCreatedBy(ctx context.Context, createdBy string) ([]TransitCommission, error) {
	const q = `SELECT commission_no, transit_ref, gross_weight_kg, surveyor_ref, cancelled_flag, created_by
		FROM qnm.transit_commission WHERE created_by = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCommissionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []TransitCommission
	for rows.Next() {
		var r TransitCommission
		if err := rows.Scan(&r.CommissionNo, &r.TransitRef, &r.GrossWeightKg, &r.SurveyorRef, &r.CancelledFlag, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitCommissionByRatePct returns every transit commission matching the rate pct.
func (s *Store) FindTransitCommissionByRatePct(ctx context.Context, ratePct float64) ([]TransitCommission, error) {
	const q = `SELECT commission_no, transit_ref, gross_weight_kg, surveyor_ref, cancelled_flag, created_by
		FROM qnm.transit_commission WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCommissionByRatePct: %w", err)
	}
	defer rows.Close()
	var out []TransitCommission
	for rows.Next() {
		var r TransitCommission
		if err := rows.Scan(&r.CommissionNo, &r.TransitRef, &r.GrossWeightKg, &r.SurveyorRef, &r.CancelledFlag, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCommissionWithinLimit4 extracts transit commission before it reaches the ledger.
func IsTransitCommissionWithinLimit4(amount float64, ceiling float64) bool {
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

