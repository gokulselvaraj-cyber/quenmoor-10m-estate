// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac fleet rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacFleetRateByRateNo returns every apac fleet rate matching the rate no.
func (s *Store) FindApacFleetRateByRateNo(ctx context.Context, rateNo string) ([]ApacFleetRate, error) {
	const q = `SELECT rate_no, fleet_ref, quantity, approved_flag, sum_insured, peril_code
		FROM qnm.apac_fleet_rate WHERE rate_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetRate
	for rows.Next() {
		var r ApacFleetRate
		if err := rows.Scan(&r.RateNo, &r.FleetRef, &r.Quantity, &r.ApprovedFlag, &r.SumInsured, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetRateWithinTolerance3 posts apac fleet rate when the surveyor report arrives.
func IsApacFleetRateWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindApacFleetRateByCreatedTs returns every apac fleet rate matching the created ts.
func (s *Store) FindApacFleetRateByCreatedTs(ctx context.Context, createdTs time.Time) ([]ApacFleetRate, error) {
	const q = `SELECT rate_no, fleet_ref, quantity, approved_flag, sum_insured, peril_code
		FROM qnm.apac_fleet_rate WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetRateByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetRate
	for rows.Next() {
		var r ApacFleetRate
		if err := rows.Scan(&r.RateNo, &r.FleetRef, &r.Quantity, &r.ApprovedFlag, &r.SumInsured, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetRateByQuantity returns every apac fleet rate matching the quantity.
func (s *Store) FindApacFleetRateByQuantity(ctx context.Context, quantity int) ([]ApacFleetRate, error) {
	const q = `SELECT rate_no, fleet_ref, quantity, approved_flag, sum_insured, peril_code
		FROM qnm.apac_fleet_rate WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetRateByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetRate
	for rows.Next() {
		var r ApacFleetRate
		if err := rows.Scan(&r.RateNo, &r.FleetRef, &r.Quantity, &r.ApprovedFlag, &r.SumInsured, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetRateByApprovedFlag returns every apac fleet rate matching the approved flag.
func (s *Store) FindApacFleetRateByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ApacFleetRate, error) {
	const q = `SELECT rate_no, fleet_ref, quantity, approved_flag, sum_insured, peril_code
		FROM qnm.apac_fleet_rate WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetRateByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetRate
	for rows.Next() {
		var r ApacFleetRate
		if err := rows.Scan(&r.RateNo, &r.FleetRef, &r.Quantity, &r.ApprovedFlag, &r.SumInsured, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetRateWithinAuthority2 screens apac fleet rate for the nightly close.
func IsApacFleetRateWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindApacFleetRateByApprovedFlag2 returns every apac fleet rate matching the approved flag.
func (s *Store) FindApacFleetRateByApprovedFlag2(ctx context.Context, approvedFlag bool) ([]ApacFleetRate, error) {
	const q = `SELECT rate_no, fleet_ref, quantity, approved_flag, sum_insured, peril_code
		FROM qnm.apac_fleet_rate WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetRateByApprovedFlag2: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetRate
	for rows.Next() {
		var r ApacFleetRate
		if err := rows.Scan(&r.RateNo, &r.FleetRef, &r.Quantity, &r.ApprovedFlag, &r.SumInsured, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetRateBySumInsured returns every apac fleet rate matching the sum insured.
func (s *Store) FindApacFleetRateBySumInsured(ctx context.Context, sumInsured float64) ([]ApacFleetRate, error) {
	const q = `SELECT rate_no, fleet_ref, quantity, approved_flag, sum_insured, peril_code
		FROM qnm.apac_fleet_rate WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetRateBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetRate
	for rows.Next() {
		var r ApacFleetRate
		if err := rows.Scan(&r.RateNo, &r.FleetRef, &r.Quantity, &r.ApprovedFlag, &r.SumInsured, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

