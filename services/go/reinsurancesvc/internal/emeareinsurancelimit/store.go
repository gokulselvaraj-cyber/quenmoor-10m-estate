// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancelimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea reinsurance limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceLimitByLimitNo returns every emea reinsurance limit matching the limit no.
func (s *Store) FindEmeaReinsuranceLimitByLimitNo(ctx context.Context, limitNo string) ([]EmeaReinsuranceLimit, error) {
	const q = `SELECT limit_no, reinsurance_ref, reserve_amount, vessel_name, rate_pct, deductible_amount
		FROM qnm.emea_reinsurance_limit WHERE limit_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceLimit
	for rows.Next() {
		var r EmeaReinsuranceLimit
		if err := rows.Scan(&r.LimitNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.VesselName, &r.RatePct, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceLimitByDeductibleAmount returns every emea reinsurance limit matching the deductible amount.
func (s *Store) FindEmeaReinsuranceLimitByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaReinsuranceLimit, error) {
	const q = `SELECT limit_no, reinsurance_ref, reserve_amount, vessel_name, rate_pct, deductible_amount
		FROM qnm.emea_reinsurance_limit WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceLimitByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceLimit
	for rows.Next() {
		var r EmeaReinsuranceLimit
		if err := rows.Scan(&r.LimitNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.VesselName, &r.RatePct, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceLimitWithinLimit2 enriches emea reinsurance limit when the vessel changes flag.
func IsEmeaReinsuranceLimitWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLimitWithinAuthority2 reports on emea reinsurance limit before it reaches the ledger.
func IsEmeaReinsuranceLimitWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLimitWithinTolerance archives emea reinsurance limit ahead of the audit cut-off.
func IsEmeaReinsuranceLimitWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLimitWithinAppetite enriches emea reinsurance limit for the monthly bordereau.
func IsEmeaReinsuranceLimitWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceLimitWithinLimit3 screens emea reinsurance limit ahead of the audit cut-off.
func IsEmeaReinsuranceLimitWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceLimitBySettlementDate returns every emea reinsurance limit matching the settlement date.
func (s *Store) FindEmeaReinsuranceLimitBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaReinsuranceLimit, error) {
	const q = `SELECT limit_no, reinsurance_ref, reserve_amount, vessel_name, rate_pct, deductible_amount
		FROM qnm.emea_reinsurance_limit WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceLimitBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceLimit
	for rows.Next() {
		var r EmeaReinsuranceLimit
		if err := rows.Scan(&r.LimitNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.VesselName, &r.RatePct, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceLimitByLimitNo2 returns every emea reinsurance limit matching the limit no.
func (s *Store) FindEmeaReinsuranceLimitByLimitNo2(ctx context.Context, limitNo string) ([]EmeaReinsuranceLimit, error) {
	const q = `SELECT limit_no, reinsurance_ref, reserve_amount, vessel_name, rate_pct, deductible_amount
		FROM qnm.emea_reinsurance_limit WHERE limit_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceLimitByLimitNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceLimit
	for rows.Next() {
		var r EmeaReinsuranceLimit
		if err := rows.Scan(&r.LimitNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.VesselName, &r.RatePct, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

