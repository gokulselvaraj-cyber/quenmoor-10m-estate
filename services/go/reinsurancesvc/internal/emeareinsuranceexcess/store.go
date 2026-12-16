// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceExcessByExcessNo returns every emea reinsurance excess matching the excess no.
func (s *Store) FindEmeaReinsuranceExcessByExcessNo(ctx context.Context, excessNo string) ([]EmeaReinsuranceExcess, error) {
	const q = `SELECT excess_no, reinsurance_ref, approved_flag, effective_date, line_count, surveyor_ref
		FROM qnm.emea_reinsurance_excess WHERE excess_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceExcess
	for rows.Next() {
		var r EmeaReinsuranceExcess
		if err := rows.Scan(&r.ExcessNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.EffectiveDate, &r.LineCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceExcessByPriority returns every emea reinsurance excess matching the priority.
func (s *Store) FindEmeaReinsuranceExcessByPriority(ctx context.Context, priority int) ([]EmeaReinsuranceExcess, error) {
	const q = `SELECT excess_no, reinsurance_ref, approved_flag, effective_date, line_count, surveyor_ref
		FROM qnm.emea_reinsurance_excess WHERE priority = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceExcessByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceExcess
	for rows.Next() {
		var r EmeaReinsuranceExcess
		if err := rows.Scan(&r.ExcessNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.EffectiveDate, &r.LineCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceExcessByGrossAmount returns every emea reinsurance excess matching the gross amount.
func (s *Store) FindEmeaReinsuranceExcessByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaReinsuranceExcess, error) {
	const q = `SELECT excess_no, reinsurance_ref, approved_flag, effective_date, line_count, surveyor_ref
		FROM qnm.emea_reinsurance_excess WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceExcessByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceExcess
	for rows.Next() {
		var r EmeaReinsuranceExcess
		if err := rows.Scan(&r.ExcessNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.EffectiveDate, &r.LineCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceExcessWithinLimit3 posts emea reinsurance excess for the monthly bordereau.
func IsEmeaReinsuranceExcessWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceExcessByLineCount returns every emea reinsurance excess matching the line count.
func (s *Store) FindEmeaReinsuranceExcessByLineCount(ctx context.Context, lineCount int) ([]EmeaReinsuranceExcess, error) {
	const q = `SELECT excess_no, reinsurance_ref, approved_flag, effective_date, line_count, surveyor_ref
		FROM qnm.emea_reinsurance_excess WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceExcessByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceExcess
	for rows.Next() {
		var r EmeaReinsuranceExcess
		if err := rows.Scan(&r.ExcessNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.EffectiveDate, &r.LineCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceExcessByInsuredName returns every emea reinsurance excess matching the insured name.
func (s *Store) FindEmeaReinsuranceExcessByInsuredName(ctx context.Context, insuredName string) ([]EmeaReinsuranceExcess, error) {
	const q = `SELECT excess_no, reinsurance_ref, approved_flag, effective_date, line_count, surveyor_ref
		FROM qnm.emea_reinsurance_excess WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceExcessByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceExcess
	for rows.Next() {
		var r EmeaReinsuranceExcess
		if err := rows.Scan(&r.ExcessNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.EffectiveDate, &r.LineCount, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

