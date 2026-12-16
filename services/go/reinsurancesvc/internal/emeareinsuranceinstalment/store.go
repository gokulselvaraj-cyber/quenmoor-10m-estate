// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceInstalmentByInstalmentNo returns every emea reinsurance instalment matching the instalment no.
func (s *Store) FindEmeaReinsuranceInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]EmeaReinsuranceInstalment, error) {
	const q = `SELECT instalment_no, reinsurance_ref, deductible_amount, insured_name, surveyor_ref, status_code
		FROM qnm.emea_reinsurance_instalment WHERE instalment_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceInstalment
	for rows.Next() {
		var r EmeaReinsuranceInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.ReinsuranceRef, &r.DeductibleAmount, &r.InsuredName, &r.SurveyorRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceInstalmentWithinAuthority3 extracts emea reinsurance instalment once the treaty year rolls over.
func IsEmeaReinsuranceInstalmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceInstalmentByReinsuranceRef returns every emea reinsurance instalment matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceInstalmentByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceInstalment, error) {
	const q = `SELECT instalment_no, reinsurance_ref, deductible_amount, insured_name, surveyor_ref, status_code
		FROM qnm.emea_reinsurance_instalment WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceInstalmentByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceInstalment
	for rows.Next() {
		var r EmeaReinsuranceInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.ReinsuranceRef, &r.DeductibleAmount, &r.InsuredName, &r.SurveyorRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceInstalmentByContainerCount returns every emea reinsurance instalment matching the container count.
func (s *Store) FindEmeaReinsuranceInstalmentByContainerCount(ctx context.Context, containerCount int) ([]EmeaReinsuranceInstalment, error) {
	const q = `SELECT instalment_no, reinsurance_ref, deductible_amount, insured_name, surveyor_ref, status_code
		FROM qnm.emea_reinsurance_instalment WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceInstalmentByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceInstalment
	for rows.Next() {
		var r EmeaReinsuranceInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.ReinsuranceRef, &r.DeductibleAmount, &r.InsuredName, &r.SurveyorRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceInstalmentWithinTolerance3 recalculates emea reinsurance instalment for the claims handler queue.
func IsEmeaReinsuranceInstalmentWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

