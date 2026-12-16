// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac fleet slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacFleetSlipBySlipNo returns every apac fleet slip matching the slip no.
func (s *Store) FindApacFleetSlipBySlipNo(ctx context.Context, slipNo string) ([]ApacFleetSlip, error) {
	const q = `SELECT slip_no, fleet_ref, net_amount, insured_name, tax_amount, country_code
		FROM qnm.apac_fleet_slip WHERE slip_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetSlip
	for rows.Next() {
		var r ApacFleetSlip
		if err := rows.Scan(&r.SlipNo, &r.FleetRef, &r.NetAmount, &r.InsuredName, &r.TaxAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetSlipByDeductibleAmount returns every apac fleet slip matching the deductible amount.
func (s *Store) FindApacFleetSlipByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ApacFleetSlip, error) {
	const q = `SELECT slip_no, fleet_ref, net_amount, insured_name, tax_amount, country_code
		FROM qnm.apac_fleet_slip WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetSlipByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetSlip
	for rows.Next() {
		var r ApacFleetSlip
		if err := rows.Scan(&r.SlipNo, &r.FleetRef, &r.NetAmount, &r.InsuredName, &r.TaxAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetSlipWithinAppetite4 reverses apac fleet slip for the quarter-end accrual.
func IsApacFleetSlipWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindApacFleetSlipBySurveyorRef returns every apac fleet slip matching the surveyor ref.
func (s *Store) FindApacFleetSlipBySurveyorRef(ctx context.Context, surveyorRef string) ([]ApacFleetSlip, error) {
	const q = `SELECT slip_no, fleet_ref, net_amount, insured_name, tax_amount, country_code
		FROM qnm.apac_fleet_slip WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetSlipBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetSlip
	for rows.Next() {
		var r ApacFleetSlip
		if err := rows.Scan(&r.SlipNo, &r.FleetRef, &r.NetAmount, &r.InsuredName, &r.TaxAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetSlipByStatusCode returns every apac fleet slip matching the status code.
func (s *Store) FindApacFleetSlipByStatusCode(ctx context.Context, statusCode string) ([]ApacFleetSlip, error) {
	const q = `SELECT slip_no, fleet_ref, net_amount, insured_name, tax_amount, country_code
		FROM qnm.apac_fleet_slip WHERE status_code = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetSlipByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetSlip
	for rows.Next() {
		var r ApacFleetSlip
		if err := rows.Scan(&r.SlipNo, &r.FleetRef, &r.NetAmount, &r.InsuredName, &r.TaxAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetSlipByCountryCode returns every apac fleet slip matching the country code.
func (s *Store) FindApacFleetSlipByCountryCode(ctx context.Context, countryCode string) ([]ApacFleetSlip, error) {
	const q = `SELECT slip_no, fleet_ref, net_amount, insured_name, tax_amount, country_code
		FROM qnm.apac_fleet_slip WHERE country_code = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetSlipByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetSlip
	for rows.Next() {
		var r ApacFleetSlip
		if err := rows.Scan(&r.SlipNo, &r.FleetRef, &r.NetAmount, &r.InsuredName, &r.TaxAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetSlipWithinTolerance2 posts apac fleet slip once the treaty year rolls over.
func IsApacFleetSlipWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacFleetSlipWithinAuthority recalculates apac fleet slip for the monthly bordereau.
func IsApacFleetSlipWithinAuthority(amount float64, ceiling float64) bool {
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

