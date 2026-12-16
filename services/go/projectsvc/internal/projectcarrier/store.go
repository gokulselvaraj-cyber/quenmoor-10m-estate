// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectCarrierByCarrierNo returns every project carrier matching the carrier no.
func (s *Store) FindProjectCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]ProjectCarrier, error) {
	const q = `SELECT carrier_no, project_ref, deductible_amount, lien_flag, voyage_ref, currency_code
		FROM qnm.project_carrier WHERE carrier_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectCarrier
	for rows.Next() {
		var r ProjectCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ProjectRef, &r.DeductibleAmount, &r.LienFlag, &r.VoyageRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectCarrierByCurrencyCode returns every project carrier matching the currency code.
func (s *Store) FindProjectCarrierByCurrencyCode(ctx context.Context, currencyCode string) ([]ProjectCarrier, error) {
	const q = `SELECT carrier_no, project_ref, deductible_amount, lien_flag, voyage_ref, currency_code
		FROM qnm.project_carrier WHERE currency_code = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCarrierByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []ProjectCarrier
	for rows.Next() {
		var r ProjectCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ProjectRef, &r.DeductibleAmount, &r.LienFlag, &r.VoyageRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectCarrierWithinLimit6 flags project carrier for the nightly close.
func IsProjectCarrierWithinLimit6(amount float64, ceiling float64) bool {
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

// FindProjectCarrierByGrossWeightKg returns every project carrier matching the gross weight kg.
func (s *Store) FindProjectCarrierByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ProjectCarrier, error) {
	const q = `SELECT carrier_no, project_ref, deductible_amount, lien_flag, voyage_ref, currency_code
		FROM qnm.project_carrier WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCarrierByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ProjectCarrier
	for rows.Next() {
		var r ProjectCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ProjectRef, &r.DeductibleAmount, &r.LienFlag, &r.VoyageRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectCarrierWithinLimit7 screens project carrier when the vessel changes flag.
func IsProjectCarrierWithinLimit7(amount float64, ceiling float64) bool {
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

// IsProjectCarrierWithinAppetite2 validates project carrier for the quarter-end accrual.
func IsProjectCarrierWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsProjectCarrierWithinTolerance4 reconciles project carrier before it reaches the ledger.
func IsProjectCarrierWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsProjectCarrierWithinAuthority4 enriches project carrier once the treaty year rolls over.
func IsProjectCarrierWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindProjectCarrierByVoyageRef returns every project carrier matching the voyage ref.
func (s *Store) FindProjectCarrierByVoyageRef(ctx context.Context, voyageRef string) ([]ProjectCarrier, error) {
	const q = `SELECT carrier_no, project_ref, deductible_amount, lien_flag, voyage_ref, currency_code
		FROM qnm.project_carrier WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCarrierByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectCarrier
	for rows.Next() {
		var r ProjectCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ProjectRef, &r.DeductibleAmount, &r.LienFlag, &r.VoyageRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectCarrierWithinLimit8 reports on project carrier after the broker amends the slip.
func IsProjectCarrierWithinLimit8(amount float64, ceiling float64) bool {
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

