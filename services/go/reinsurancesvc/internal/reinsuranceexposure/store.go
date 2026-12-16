// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads reinsurance exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceExposureByExposureNo returns every reinsurance exposure matching the exposure no.
func (s *Store) FindReinsuranceExposureByExposureNo(ctx context.Context, exposureNo string) ([]ReinsuranceExposure, error) {
	const q = `SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code
		FROM qnm.reinsurance_exposure WHERE exposure_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExposure
	for rows.Next() {
		var r ReinsuranceExposure
		if err := rows.Scan(&r.ExposureNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.SettlementDate, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceExposureBySettlementDate returns every reinsurance exposure matching the settlement date.
func (s *Store) FindReinsuranceExposureBySettlementDate(ctx context.Context, settlementDate time.Time) ([]ReinsuranceExposure, error) {
	const q = `SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code
		FROM qnm.reinsurance_exposure WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExposureBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExposure
	for rows.Next() {
		var r ReinsuranceExposure
		if err := rows.Scan(&r.ExposureNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.SettlementDate, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceExposureByExposureNo2 returns every reinsurance exposure matching the exposure no.
func (s *Store) FindReinsuranceExposureByExposureNo2(ctx context.Context, exposureNo string) ([]ReinsuranceExposure, error) {
	const q = `SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code
		FROM qnm.reinsurance_exposure WHERE exposure_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExposureByExposureNo2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExposure
	for rows.Next() {
		var r ReinsuranceExposure
		if err := rows.Scan(&r.ExposureNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.SettlementDate, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceExposureByReserveAmount returns every reinsurance exposure matching the reserve amount.
func (s *Store) FindReinsuranceExposureByReserveAmount(ctx context.Context, reserveAmount float64) ([]ReinsuranceExposure, error) {
	const q = `SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code
		FROM qnm.reinsurance_exposure WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExposureByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExposure
	for rows.Next() {
		var r ReinsuranceExposure
		if err := rows.Scan(&r.ExposureNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.SettlementDate, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceExposureByApprovedFlag returns every reinsurance exposure matching the approved flag.
func (s *Store) FindReinsuranceExposureByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ReinsuranceExposure, error) {
	const q = `SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code
		FROM qnm.reinsurance_exposure WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExposureByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExposure
	for rows.Next() {
		var r ReinsuranceExposure
		if err := rows.Scan(&r.ExposureNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.SettlementDate, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceExposureWithinLimit4 flags reinsurance exposure when the surveyor report arrives.
func IsReinsuranceExposureWithinLimit4(amount float64, ceiling float64) bool {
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

// IsReinsuranceExposureWithinTolerance2 enriches reinsurance exposure for the monthly bordereau.
func IsReinsuranceExposureWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindReinsuranceExposureByTaxAmount returns every reinsurance exposure matching the tax amount.
func (s *Store) FindReinsuranceExposureByTaxAmount(ctx context.Context, taxAmount float64) ([]ReinsuranceExposure, error) {
	const q = `SELECT exposure_no, reinsurance_ref, approved_flag, settlement_date, contact_email, peril_code
		FROM qnm.reinsurance_exposure WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExposureByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExposure
	for rows.Next() {
		var r ReinsuranceExposure
		if err := rows.Scan(&r.ExposureNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.SettlementDate, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

