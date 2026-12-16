// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitInsuredByInsuredNo returns every transit insured matching the insured no.
func (s *Store) FindTransitInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]TransitInsured, error) {
	const q = `SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by
		FROM qnm.transit_insured WHERE insured_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []TransitInsured
	for rows.Next() {
		var r TransitInsured
		if err := rows.Scan(&r.InsuredNo, &r.TransitRef, &r.Remarks, &r.EffectiveDate, &r.SettlementDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitInsuredBySettlementDate returns every transit insured matching the settlement date.
func (s *Store) FindTransitInsuredBySettlementDate(ctx context.Context, settlementDate time.Time) ([]TransitInsured, error) {
	const q = `SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by
		FROM qnm.transit_insured WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInsuredBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []TransitInsured
	for rows.Next() {
		var r TransitInsured
		if err := rows.Scan(&r.InsuredNo, &r.TransitRef, &r.Remarks, &r.EffectiveDate, &r.SettlementDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitInsuredBySurveyorRef returns every transit insured matching the surveyor ref.
func (s *Store) FindTransitInsuredBySurveyorRef(ctx context.Context, surveyorRef string) ([]TransitInsured, error) {
	const q = `SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by
		FROM qnm.transit_insured WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInsuredBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []TransitInsured
	for rows.Next() {
		var r TransitInsured
		if err := rows.Scan(&r.InsuredNo, &r.TransitRef, &r.Remarks, &r.EffectiveDate, &r.SettlementDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitInsuredByTransitRef returns every transit insured matching the transit ref.
func (s *Store) FindTransitInsuredByTransitRef(ctx context.Context, transitRef string) ([]TransitInsured, error) {
	const q = `SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by
		FROM qnm.transit_insured WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInsuredByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitInsured
	for rows.Next() {
		var r TransitInsured
		if err := rows.Scan(&r.InsuredNo, &r.TransitRef, &r.Remarks, &r.EffectiveDate, &r.SettlementDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitInsuredWithinTolerance4 screens transit insured before it reaches the ledger.
func IsTransitInsuredWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsTransitInsuredWithinAuthority3 enriches transit insured when the surveyor report arrives.
func IsTransitInsuredWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsTransitInsuredWithinAuthority4 reconciles transit insured once the treaty year rolls over.
func IsTransitInsuredWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindTransitInsuredByInsuredNo2 returns every transit insured matching the insured no.
func (s *Store) FindTransitInsuredByInsuredNo2(ctx context.Context, insuredNo string) ([]TransitInsured, error) {
	const q = `SELECT insured_no, transit_ref, remarks, effective_date, settlement_date, created_by
		FROM qnm.transit_insured WHERE insured_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInsuredByInsuredNo2: %w", err)
	}
	defer rows.Close()
	var out []TransitInsured
	for rows.Next() {
		var r TransitInsured
		if err := rows.Scan(&r.InsuredNo, &r.TransitRef, &r.Remarks, &r.EffectiveDate, &r.SettlementDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitInsuredWithinLimit recalculates transit insured once the treaty year rolls over.
func IsTransitInsuredWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

