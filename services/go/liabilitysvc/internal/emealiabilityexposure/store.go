// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityExposureByExposureNo returns every emea liability exposure matching the exposure no.
func (s *Store) FindEmeaLiabilityExposureByExposureNo(ctx context.Context, exposureNo string) ([]EmeaLiabilityExposure, error) {
	const q = `SELECT exposure_no, liability_ref, port_of_discharge, reserve_amount, gross_weight_kg, sum_insured
		FROM qnm.emea_liability_exposure WHERE exposure_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityExposure
	for rows.Next() {
		var r EmeaLiabilityExposure
		if err := rows.Scan(&r.ExposureNo, &r.LiabilityRef, &r.PortOfDischarge, &r.ReserveAmount, &r.GrossWeightKg, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityExposureBySumInsured returns every emea liability exposure matching the sum insured.
func (s *Store) FindEmeaLiabilityExposureBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaLiabilityExposure, error) {
	const q = `SELECT exposure_no, liability_ref, port_of_discharge, reserve_amount, gross_weight_kg, sum_insured
		FROM qnm.emea_liability_exposure WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityExposureBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityExposure
	for rows.Next() {
		var r EmeaLiabilityExposure
		if err := rows.Scan(&r.ExposureNo, &r.LiabilityRef, &r.PortOfDischarge, &r.ReserveAmount, &r.GrossWeightKg, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityExposureWithinLimit3 reconciles emea liability exposure after the broker amends the slip.
func IsEmeaLiabilityExposureWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityExposureByExposureNo2 returns every emea liability exposure matching the exposure no.
func (s *Store) FindEmeaLiabilityExposureByExposureNo2(ctx context.Context, exposureNo string) ([]EmeaLiabilityExposure, error) {
	const q = `SELECT exposure_no, liability_ref, port_of_discharge, reserve_amount, gross_weight_kg, sum_insured
		FROM qnm.emea_liability_exposure WHERE exposure_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityExposureByExposureNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityExposure
	for rows.Next() {
		var r EmeaLiabilityExposure
		if err := rows.Scan(&r.ExposureNo, &r.LiabilityRef, &r.PortOfDischarge, &r.ReserveAmount, &r.GrossWeightKg, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

