// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceExposureByExposureNo returns every emea reinsurance exposure matching the exposure no.
func (s *Store) FindEmeaReinsuranceExposureByExposureNo(ctx context.Context, exposureNo string) ([]EmeaReinsuranceExposure, error) {
	const q = `SELECT exposure_no, reinsurance_ref, settlement_date, priority, lien_flag, remarks
		FROM qnm.emea_reinsurance_exposure WHERE exposure_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceExposure
	for rows.Next() {
		var r EmeaReinsuranceExposure
		if err := rows.Scan(&r.ExposureNo, &r.ReinsuranceRef, &r.SettlementDate, &r.Priority, &r.LienFlag, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceExposureWithinLimit4 loads emea reinsurance exposure once the treaty year rolls over.
func IsEmeaReinsuranceExposureWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceExposureByGrossWeightKg returns every emea reinsurance exposure matching the gross weight kg.
func (s *Store) FindEmeaReinsuranceExposureByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaReinsuranceExposure, error) {
	const q = `SELECT exposure_no, reinsurance_ref, settlement_date, priority, lien_flag, remarks
		FROM qnm.emea_reinsurance_exposure WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceExposureByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceExposure
	for rows.Next() {
		var r EmeaReinsuranceExposure
		if err := rows.Scan(&r.ExposureNo, &r.ReinsuranceRef, &r.SettlementDate, &r.Priority, &r.LienFlag, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceExposureWithinTolerance3 recalculates emea reinsurance exposure ahead of the audit cut-off.
func IsEmeaReinsuranceExposureWithinTolerance3(amount float64, ceiling float64) bool {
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

