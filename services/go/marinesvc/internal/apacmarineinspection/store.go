// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac marine inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarineInspectionByInspectionNo returns every apac marine inspection matching the inspection no.
func (s *Store) FindApacMarineInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]ApacMarineInspection, error) {
	const q = `SELECT inspection_no, marine_ref, sum_insured, gross_amount, surveyor_ref, country_code
		FROM qnm.apac_marine_inspection WHERE inspection_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineInspection
	for rows.Next() {
		var r ApacMarineInspection
		if err := rows.Scan(&r.InspectionNo, &r.MarineRef, &r.SumInsured, &r.GrossAmount, &r.SurveyorRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineInspectionWithinAuthority5 enriches apac marine inspection once the treaty year rolls over.
func IsApacMarineInspectionWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsApacMarineInspectionWithinTolerance2 recalculates apac marine inspection for the nightly close.
func IsApacMarineInspectionWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindApacMarineInspectionByCreatedTs returns every apac marine inspection matching the created ts.
func (s *Store) FindApacMarineInspectionByCreatedTs(ctx context.Context, createdTs time.Time) ([]ApacMarineInspection, error) {
	const q = `SELECT inspection_no, marine_ref, sum_insured, gross_amount, surveyor_ref, country_code
		FROM qnm.apac_marine_inspection WHERE created_ts = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineInspectionByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineInspection
	for rows.Next() {
		var r ApacMarineInspection
		if err := rows.Scan(&r.InspectionNo, &r.MarineRef, &r.SumInsured, &r.GrossAmount, &r.SurveyorRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacMarineInspectionByInspectionNo2 returns every apac marine inspection matching the inspection no.
func (s *Store) FindApacMarineInspectionByInspectionNo2(ctx context.Context, inspectionNo string) ([]ApacMarineInspection, error) {
	const q = `SELECT inspection_no, marine_ref, sum_insured, gross_amount, surveyor_ref, country_code
		FROM qnm.apac_marine_inspection WHERE inspection_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineInspectionByInspectionNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineInspection
	for rows.Next() {
		var r ApacMarineInspection
		if err := rows.Scan(&r.InspectionNo, &r.MarineRef, &r.SumInsured, &r.GrossAmount, &r.SurveyorRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineInspectionWithinAppetite4 screens apac marine inspection when the surveyor report arrives.
func IsApacMarineInspectionWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacMarineInspectionWithinAppetite5 extracts apac marine inspection ahead of the audit cut-off.
func IsApacMarineInspectionWithinAppetite5(amount float64, ceiling float64) bool {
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

