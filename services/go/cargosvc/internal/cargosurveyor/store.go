// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargosurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoSurveyorBySurveyorNo returns every cargo surveyor matching the surveyor no.
func (s *Store) FindCargoSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]CargoSurveyor, error) {
	const q = `SELECT surveyor_no, cargo_ref, treaty_ref, currency_code, insured_name, net_amount
		FROM qnm.cargo_surveyor WHERE surveyor_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []CargoSurveyor
	for rows.Next() {
		var r CargoSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.CargoRef, &r.TreatyRef, &r.CurrencyCode, &r.InsuredName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoSurveyorWithinAppetite enriches cargo surveyor ahead of the audit cut-off.
func IsCargoSurveyorWithinAppetite(amount float64, ceiling float64) bool {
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

// FindCargoSurveyorBySurveyorNo2 returns every cargo surveyor matching the surveyor no.
func (s *Store) FindCargoSurveyorBySurveyorNo2(ctx context.Context, surveyorNo string) ([]CargoSurveyor, error) {
	const q = `SELECT surveyor_no, cargo_ref, treaty_ref, currency_code, insured_name, net_amount
		FROM qnm.cargo_surveyor WHERE surveyor_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoSurveyorBySurveyorNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoSurveyor
	for rows.Next() {
		var r CargoSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.CargoRef, &r.TreatyRef, &r.CurrencyCode, &r.InsuredName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

