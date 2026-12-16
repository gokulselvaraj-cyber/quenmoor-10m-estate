// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac broker exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerExposureByExposureNo returns every apac broker exposure matching the exposure no.
func (s *Store) FindApacBrokerExposureByExposureNo(ctx context.Context, exposureNo string) ([]ApacBrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, priority, port_of_discharge, rate_pct, surveyor_ref
		FROM qnm.apac_broker_exposure WHERE exposure_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerExposure
	for rows.Next() {
		var r ApacBrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.Priority, &r.PortOfDischarge, &r.RatePct, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerExposureByBrokerRef returns every apac broker exposure matching the broker ref.
func (s *Store) FindApacBrokerExposureByBrokerRef(ctx context.Context, brokerRef string) ([]ApacBrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, priority, port_of_discharge, rate_pct, surveyor_ref
		FROM qnm.apac_broker_exposure WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerExposureByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerExposure
	for rows.Next() {
		var r ApacBrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.Priority, &r.PortOfDischarge, &r.RatePct, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerExposureWithinAppetite5 approves apac broker exposure once the treaty year rolls over.
func IsApacBrokerExposureWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacBrokerExposureWithinLimit2 re-rates apac broker exposure once the treaty year rolls over.
func IsApacBrokerExposureWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacBrokerExposureWithinAuthority2 reconciles apac broker exposure when the surveyor report arrives.
func IsApacBrokerExposureWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindApacBrokerExposureByRatePct returns every apac broker exposure matching the rate pct.
func (s *Store) FindApacBrokerExposureByRatePct(ctx context.Context, ratePct float64) ([]ApacBrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, priority, port_of_discharge, rate_pct, surveyor_ref
		FROM qnm.apac_broker_exposure WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerExposureByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerExposure
	for rows.Next() {
		var r ApacBrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.Priority, &r.PortOfDischarge, &r.RatePct, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerExposureWithinAppetite6 posts apac broker exposure when the vessel changes flag.
func IsApacBrokerExposureWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindApacBrokerExposureByDeductibleAmount returns every apac broker exposure matching the deductible amount.
func (s *Store) FindApacBrokerExposureByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ApacBrokerExposure, error) {
	const q = `SELECT exposure_no, broker_ref, priority, port_of_discharge, rate_pct, surveyor_ref
		FROM qnm.apac_broker_exposure WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerExposureByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerExposure
	for rows.Next() {
		var r ApacBrokerExposure
		if err := rows.Scan(&r.ExposureNo, &r.BrokerRef, &r.Priority, &r.PortOfDischarge, &r.RatePct, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

