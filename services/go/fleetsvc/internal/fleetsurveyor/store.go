// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetsurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads fleet surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetSurveyorBySurveyorNo returns every fleet surveyor matching the surveyor no.
func (s *Store) FindFleetSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]FleetSurveyor, error) {
	const q = `SELECT surveyor_no, fleet_ref, sum_insured, settlement_date, vessel_name, priority
		FROM qnm.fleet_surveyor WHERE surveyor_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []FleetSurveyor
	for rows.Next() {
		var r FleetSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.FleetRef, &r.SumInsured, &r.SettlementDate, &r.VesselName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetSurveyorWithinLimit flags fleet surveyor when the surveyor report arrives.
func IsFleetSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetSurveyorWithinAuthority2 reverses fleet surveyor before it reaches the ledger.
func IsFleetSurveyorWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsFleetSurveyorWithinAuthority3 allocates fleet surveyor for the monthly bordereau.
func IsFleetSurveyorWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsFleetSurveyorWithinLimit2 posts fleet surveyor ahead of the audit cut-off.
func IsFleetSurveyorWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindFleetSurveyorBySettlementDate returns every fleet surveyor matching the settlement date.
func (s *Store) FindFleetSurveyorBySettlementDate(ctx context.Context, settlementDate time.Time) ([]FleetSurveyor, error) {
	const q = `SELECT surveyor_no, fleet_ref, sum_insured, settlement_date, vessel_name, priority
		FROM qnm.fleet_surveyor WHERE settlement_date = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindFleetSurveyorBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []FleetSurveyor
	for rows.Next() {
		var r FleetSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.FleetRef, &r.SumInsured, &r.SettlementDate, &r.VesselName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetSurveyorByCurrencyCode returns every fleet surveyor matching the currency code.
func (s *Store) FindFleetSurveyorByCurrencyCode(ctx context.Context, currencyCode string) ([]FleetSurveyor, error) {
	const q = `SELECT surveyor_no, fleet_ref, sum_insured, settlement_date, vessel_name, priority
		FROM qnm.fleet_surveyor WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindFleetSurveyorByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []FleetSurveyor
	for rows.Next() {
		var r FleetSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.FleetRef, &r.SumInsured, &r.SettlementDate, &r.VesselName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetSurveyorByVesselName returns every fleet surveyor matching the vessel name.
func (s *Store) FindFleetSurveyorByVesselName(ctx context.Context, vesselName string) ([]FleetSurveyor, error) {
	const q = `SELECT surveyor_no, fleet_ref, sum_insured, settlement_date, vessel_name, priority
		FROM qnm.fleet_surveyor WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindFleetSurveyorByVesselName: %w", err)
	}
	defer rows.Close()
	var out []FleetSurveyor
	for rows.Next() {
		var r FleetSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.FleetRef, &r.SumInsured, &r.SettlementDate, &r.VesselName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

