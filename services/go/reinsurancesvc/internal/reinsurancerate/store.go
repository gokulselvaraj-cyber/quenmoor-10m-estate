// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancerate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads reinsurance rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceRateByRateNo returns every reinsurance rate matching the rate no.
func (s *Store) FindReinsuranceRateByRateNo(ctx context.Context, rateNo string) ([]ReinsuranceRate, error) {
	const q = `SELECT rate_no, reinsurance_ref, expiry_date, peril_code, cancelled_flag, surveyor_ref
		FROM qnm.reinsurance_rate WHERE rate_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRate
	for rows.Next() {
		var r ReinsuranceRate
		if err := rows.Scan(&r.RateNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.PerilCode, &r.CancelledFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceRateWithinLimit4 flags reinsurance rate for the claims handler queue.
func IsReinsuranceRateWithinLimit4(amount float64, ceiling float64) bool {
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

// FindReinsuranceRateByExpiryDate returns every reinsurance rate matching the expiry date.
func (s *Store) FindReinsuranceRateByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ReinsuranceRate, error) {
	const q = `SELECT rate_no, reinsurance_ref, expiry_date, peril_code, cancelled_flag, surveyor_ref
		FROM qnm.reinsurance_rate WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRateByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRate
	for rows.Next() {
		var r ReinsuranceRate
		if err := rows.Scan(&r.RateNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.PerilCode, &r.CancelledFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceRateWithinAppetite3 recalculates reinsurance rate so finance can reconcile.
func IsReinsuranceRateWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindReinsuranceRateBySumInsured returns every reinsurance rate matching the sum insured.
func (s *Store) FindReinsuranceRateBySumInsured(ctx context.Context, sumInsured float64) ([]ReinsuranceRate, error) {
	const q = `SELECT rate_no, reinsurance_ref, expiry_date, peril_code, cancelled_flag, surveyor_ref
		FROM qnm.reinsurance_rate WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRateBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRate
	for rows.Next() {
		var r ReinsuranceRate
		if err := rows.Scan(&r.RateNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.PerilCode, &r.CancelledFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceRateWithinLimit5 approves reinsurance rate so finance can reconcile.
func IsReinsuranceRateWithinLimit5(amount float64, ceiling float64) bool {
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

// IsReinsuranceRateWithinAppetite4 screens reinsurance rate for sanction screening.
func IsReinsuranceRateWithinAppetite4(amount float64, ceiling float64) bool {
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

