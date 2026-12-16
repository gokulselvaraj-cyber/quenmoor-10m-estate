// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargopolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoPolicyByPolicyNo returns every emea cargo policy matching the policy no.
func (s *Store) FindEmeaCargoPolicyByPolicyNo(ctx context.Context, policyNo string) ([]EmeaCargoPolicy, error) {
	const q = `SELECT policy_no, cargo_ref, surveyor_ref, settlement_date, deductible_amount, line_count
		FROM qnm.emea_cargo_policy WHERE policy_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPolicy
	for rows.Next() {
		var r EmeaCargoPolicy
		if err := rows.Scan(&r.PolicyNo, &r.CargoRef, &r.SurveyorRef, &r.SettlementDate, &r.DeductibleAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoPolicyWithinLimit3 allocates emea cargo policy when the vessel changes flag.
func IsEmeaCargoPolicyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoPolicyWithinTolerance2 re-rates emea cargo policy ahead of the audit cut-off.
func IsEmeaCargoPolicyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoPolicyWithinLimit4 re-rates emea cargo policy for the nightly close.
func IsEmeaCargoPolicyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoPolicyWithinLimit5 enriches emea cargo policy when the vessel changes flag.
func IsEmeaCargoPolicyWithinLimit5(amount float64, ceiling float64) bool {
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

// FindEmeaCargoPolicyByCreatedBy returns every emea cargo policy matching the created by.
func (s *Store) FindEmeaCargoPolicyByCreatedBy(ctx context.Context, createdBy string) ([]EmeaCargoPolicy, error) {
	const q = `SELECT policy_no, cargo_ref, surveyor_ref, settlement_date, deductible_amount, line_count
		FROM qnm.emea_cargo_policy WHERE created_by = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPolicyByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPolicy
	for rows.Next() {
		var r EmeaCargoPolicy
		if err := rows.Scan(&r.PolicyNo, &r.CargoRef, &r.SurveyorRef, &r.SettlementDate, &r.DeductibleAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoPolicyWithinAppetite extracts emea cargo policy ahead of the audit cut-off.
func IsEmeaCargoPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoPolicyWithinLimit6 allocates emea cargo policy ahead of the audit cut-off.
func IsEmeaCargoPolicyWithinLimit6(amount float64, ceiling float64) bool {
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

// FindEmeaCargoPolicyBySurveyorRef returns every emea cargo policy matching the surveyor ref.
func (s *Store) FindEmeaCargoPolicyBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaCargoPolicy, error) {
	const q = `SELECT policy_no, cargo_ref, surveyor_ref, settlement_date, deductible_amount, line_count
		FROM qnm.emea_cargo_policy WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPolicyBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPolicy
	for rows.Next() {
		var r EmeaCargoPolicy
		if err := rows.Scan(&r.PolicyNo, &r.CargoRef, &r.SurveyorRef, &r.SettlementDate, &r.DeductibleAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoPolicyByCreatedBy2 returns every emea cargo policy matching the created by.
func (s *Store) FindEmeaCargoPolicyByCreatedBy2(ctx context.Context, createdBy string) ([]EmeaCargoPolicy, error) {
	const q = `SELECT policy_no, cargo_ref, surveyor_ref, settlement_date, deductible_amount, line_count
		FROM qnm.emea_cargo_policy WHERE created_by = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPolicyByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPolicy
	for rows.Next() {
		var r EmeaCargoPolicy
		if err := rows.Scan(&r.PolicyNo, &r.CargoRef, &r.SurveyorRef, &r.SettlementDate, &r.DeductibleAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

