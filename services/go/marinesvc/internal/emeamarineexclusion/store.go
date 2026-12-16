// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineExclusionByExclusionNo returns every emea marine exclusion matching the exclusion no.
func (s *Store) FindEmeaMarineExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]EmeaMarineExclusion, error) {
	const q = `SELECT exclusion_no, marine_ref, remarks, surveyor_ref, currency_code, reserve_amount
		FROM qnm.emea_marine_exclusion WHERE exclusion_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineExclusion
	for rows.Next() {
		var r EmeaMarineExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.MarineRef, &r.Remarks, &r.SurveyorRef, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineExclusionWithinTolerance3 extracts emea marine exclusion ahead of the audit cut-off.
func IsEmeaMarineExclusionWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaMarineExclusionBySurveyorRef returns every emea marine exclusion matching the surveyor ref.
func (s *Store) FindEmeaMarineExclusionBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaMarineExclusion, error) {
	const q = `SELECT exclusion_no, marine_ref, remarks, surveyor_ref, currency_code, reserve_amount
		FROM qnm.emea_marine_exclusion WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineExclusionBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineExclusion
	for rows.Next() {
		var r EmeaMarineExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.MarineRef, &r.Remarks, &r.SurveyorRef, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineExclusionByCreatedTs returns every emea marine exclusion matching the created ts.
func (s *Store) FindEmeaMarineExclusionByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaMarineExclusion, error) {
	const q = `SELECT exclusion_no, marine_ref, remarks, surveyor_ref, currency_code, reserve_amount
		FROM qnm.emea_marine_exclusion WHERE created_ts = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineExclusionByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineExclusion
	for rows.Next() {
		var r EmeaMarineExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.MarineRef, &r.Remarks, &r.SurveyorRef, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

