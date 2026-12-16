// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsurancePerilByPerilNo returns every emea reinsurance peril matching the peril no.
func (s *Store) FindEmeaReinsurancePerilByPerilNo(ctx context.Context, perilNo string) ([]EmeaReinsurancePeril, error) {
	const q = `SELECT peril_no, reinsurance_ref, surveyor_ref, lien_flag, priority, gross_weight_kg
		FROM qnm.emea_reinsurance_peril WHERE peril_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePeril
	for rows.Next() {
		var r EmeaReinsurancePeril
		if err := rows.Scan(&r.PerilNo, &r.ReinsuranceRef, &r.SurveyorRef, &r.LienFlag, &r.Priority, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsurancePerilWithinAuthority2 screens emea reinsurance peril ahead of the audit cut-off.
func IsEmeaReinsurancePerilWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsurancePerilByInsuredName returns every emea reinsurance peril matching the insured name.
func (s *Store) FindEmeaReinsurancePerilByInsuredName(ctx context.Context, insuredName string) ([]EmeaReinsurancePeril, error) {
	const q = `SELECT peril_no, reinsurance_ref, surveyor_ref, lien_flag, priority, gross_weight_kg
		FROM qnm.emea_reinsurance_peril WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePerilByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePeril
	for rows.Next() {
		var r EmeaReinsurancePeril
		if err := rows.Scan(&r.PerilNo, &r.ReinsuranceRef, &r.SurveyorRef, &r.LienFlag, &r.Priority, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsurancePerilByPerilNo2 returns every emea reinsurance peril matching the peril no.
func (s *Store) FindEmeaReinsurancePerilByPerilNo2(ctx context.Context, perilNo string) ([]EmeaReinsurancePeril, error) {
	const q = `SELECT peril_no, reinsurance_ref, surveyor_ref, lien_flag, priority, gross_weight_kg
		FROM qnm.emea_reinsurance_peril WHERE peril_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePerilByPerilNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePeril
	for rows.Next() {
		var r EmeaReinsurancePeril
		if err := rows.Scan(&r.PerilNo, &r.ReinsuranceRef, &r.SurveyorRef, &r.LienFlag, &r.Priority, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

