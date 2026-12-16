// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsuranceendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac reinsurance endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacReinsuranceEndorsementByEndorsementNo returns every apac reinsurance endorsement matching the endorsement no.
func (s *Store) FindApacReinsuranceEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]ApacReinsuranceEndorsement, error) {
	const q = `SELECT endorsement_no, reinsurance_ref, effective_date, net_amount, updated_ts, country_code
		FROM qnm.apac_reinsurance_endorsement WHERE endorsement_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceEndorsement
	for rows.Next() {
		var r ApacReinsuranceEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.NetAmount, &r.UpdatedTs, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceEndorsementByEffectiveDate returns every apac reinsurance endorsement matching the effective date.
func (s *Store) FindApacReinsuranceEndorsementByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ApacReinsuranceEndorsement, error) {
	const q = `SELECT endorsement_no, reinsurance_ref, effective_date, net_amount, updated_ts, country_code
		FROM qnm.apac_reinsurance_endorsement WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceEndorsementByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceEndorsement
	for rows.Next() {
		var r ApacReinsuranceEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.NetAmount, &r.UpdatedTs, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceEndorsementByCountryCode returns every apac reinsurance endorsement matching the country code.
func (s *Store) FindApacReinsuranceEndorsementByCountryCode(ctx context.Context, countryCode string) ([]ApacReinsuranceEndorsement, error) {
	const q = `SELECT endorsement_no, reinsurance_ref, effective_date, net_amount, updated_ts, country_code
		FROM qnm.apac_reinsurance_endorsement WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceEndorsementByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceEndorsement
	for rows.Next() {
		var r ApacReinsuranceEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.NetAmount, &r.UpdatedTs, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceEndorsementByReinsuranceRef returns every apac reinsurance endorsement matching the reinsurance ref.
func (s *Store) FindApacReinsuranceEndorsementByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ApacReinsuranceEndorsement, error) {
	const q = `SELECT endorsement_no, reinsurance_ref, effective_date, net_amount, updated_ts, country_code
		FROM qnm.apac_reinsurance_endorsement WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceEndorsementByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceEndorsement
	for rows.Next() {
		var r ApacReinsuranceEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.NetAmount, &r.UpdatedTs, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceEndorsementWithinTolerance approves apac reinsurance endorsement for the quarter-end accrual.
func IsApacReinsuranceEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// FindApacReinsuranceEndorsementByEndorsementNo2 returns every apac reinsurance endorsement matching the endorsement no.
func (s *Store) FindApacReinsuranceEndorsementByEndorsementNo2(ctx context.Context, endorsementNo string) ([]ApacReinsuranceEndorsement, error) {
	const q = `SELECT endorsement_no, reinsurance_ref, effective_date, net_amount, updated_ts, country_code
		FROM qnm.apac_reinsurance_endorsement WHERE endorsement_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceEndorsementByEndorsementNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceEndorsement
	for rows.Next() {
		var r ApacReinsuranceEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.NetAmount, &r.UpdatedTs, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

