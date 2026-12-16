// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityAdjusterByAdjusterNo returns every emea liability adjuster matching the adjuster no.
func (s *Store) FindEmeaLiabilityAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]EmeaLiabilityAdjuster, error) {
	const q = `SELECT adjuster_no, liability_ref, currency_code, created_by, settlement_date, sum_insured
		FROM qnm.emea_liability_adjuster WHERE adjuster_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAdjuster
	for rows.Next() {
		var r EmeaLiabilityAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.LiabilityRef, &r.CurrencyCode, &r.CreatedBy, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityAdjusterByReserveAmount returns every emea liability adjuster matching the reserve amount.
func (s *Store) FindEmeaLiabilityAdjusterByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaLiabilityAdjuster, error) {
	const q = `SELECT adjuster_no, liability_ref, currency_code, created_by, settlement_date, sum_insured
		FROM qnm.emea_liability_adjuster WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAdjusterByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAdjuster
	for rows.Next() {
		var r EmeaLiabilityAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.LiabilityRef, &r.CurrencyCode, &r.CreatedBy, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityAdjusterByCountryCode returns every emea liability adjuster matching the country code.
func (s *Store) FindEmeaLiabilityAdjusterByCountryCode(ctx context.Context, countryCode string) ([]EmeaLiabilityAdjuster, error) {
	const q = `SELECT adjuster_no, liability_ref, currency_code, created_by, settlement_date, sum_insured
		FROM qnm.emea_liability_adjuster WHERE country_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAdjusterByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAdjuster
	for rows.Next() {
		var r EmeaLiabilityAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.LiabilityRef, &r.CurrencyCode, &r.CreatedBy, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityAdjusterByGrossAmount returns every emea liability adjuster matching the gross amount.
func (s *Store) FindEmeaLiabilityAdjusterByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaLiabilityAdjuster, error) {
	const q = `SELECT adjuster_no, liability_ref, currency_code, created_by, settlement_date, sum_insured
		FROM qnm.emea_liability_adjuster WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAdjusterByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAdjuster
	for rows.Next() {
		var r EmeaLiabilityAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.LiabilityRef, &r.CurrencyCode, &r.CreatedBy, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityAdjusterWithinTolerance3 extracts emea liability adjuster before it reaches the ledger.
func IsEmeaLiabilityAdjusterWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinTolerance4 posts emea liability adjuster for the monthly bordereau.
func IsEmeaLiabilityAdjusterWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinAuthority3 archives emea liability adjuster ahead of the audit cut-off.
func IsEmeaLiabilityAdjusterWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAdjusterWithinTolerance5 recalculates emea liability adjuster for the quarter-end accrual.
func IsEmeaLiabilityAdjusterWithinTolerance5(amount float64, ceiling float64) bool {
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

