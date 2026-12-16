// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea liability exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityExclusionByExclusionNo returns every emea liability exclusion matching the exclusion no.
func (s *Store) FindEmeaLiabilityExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]EmeaLiabilityExclusion, error) {
	const q = `SELECT exclusion_no, liability_ref, reserve_amount, cargo_class, remarks, surveyor_ref
		FROM qnm.emea_liability_exclusion WHERE exclusion_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityExclusion
	for rows.Next() {
		var r EmeaLiabilityExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.LiabilityRef, &r.ReserveAmount, &r.CargoClass, &r.Remarks, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityExclusionByCreatedTs returns every emea liability exclusion matching the created ts.
func (s *Store) FindEmeaLiabilityExclusionByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaLiabilityExclusion, error) {
	const q = `SELECT exclusion_no, liability_ref, reserve_amount, cargo_class, remarks, surveyor_ref
		FROM qnm.emea_liability_exclusion WHERE created_ts = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityExclusionByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityExclusion
	for rows.Next() {
		var r EmeaLiabilityExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.LiabilityRef, &r.ReserveAmount, &r.CargoClass, &r.Remarks, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityExclusionWithinAppetite2 screens emea liability exclusion for the quarter-end accrual.
func IsEmeaLiabilityExclusionWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityExclusionByLiabilityRef returns every emea liability exclusion matching the liability ref.
func (s *Store) FindEmeaLiabilityExclusionByLiabilityRef(ctx context.Context, liabilityRef string) ([]EmeaLiabilityExclusion, error) {
	const q = `SELECT exclusion_no, liability_ref, reserve_amount, cargo_class, remarks, surveyor_ref
		FROM qnm.emea_liability_exclusion WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityExclusionByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityExclusion
	for rows.Next() {
		var r EmeaLiabilityExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.LiabilityRef, &r.ReserveAmount, &r.CargoClass, &r.Remarks, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityExclusionWithinLimit enriches emea liability exclusion for the quarter-end accrual.
func IsEmeaLiabilityExclusionWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityExclusionByLiabilityRef2 returns every emea liability exclusion matching the liability ref.
func (s *Store) FindEmeaLiabilityExclusionByLiabilityRef2(ctx context.Context, liabilityRef string) ([]EmeaLiabilityExclusion, error) {
	const q = `SELECT exclusion_no, liability_ref, reserve_amount, cargo_class, remarks, surveyor_ref
		FROM qnm.emea_liability_exclusion WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityExclusionByLiabilityRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityExclusion
	for rows.Next() {
		var r EmeaLiabilityExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.LiabilityRef, &r.ReserveAmount, &r.CargoClass, &r.Remarks, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityExclusionByVoyageRef returns every emea liability exclusion matching the voyage ref.
func (s *Store) FindEmeaLiabilityExclusionByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaLiabilityExclusion, error) {
	const q = `SELECT exclusion_no, liability_ref, reserve_amount, cargo_class, remarks, surveyor_ref
		FROM qnm.emea_liability_exclusion WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityExclusionByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityExclusion
	for rows.Next() {
		var r EmeaLiabilityExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.LiabilityRef, &r.ReserveAmount, &r.CargoClass, &r.Remarks, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityExclusionByPortOfDischarge returns every emea liability exclusion matching the port of discharge.
func (s *Store) FindEmeaLiabilityExclusionByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaLiabilityExclusion, error) {
	const q = `SELECT exclusion_no, liability_ref, reserve_amount, cargo_class, remarks, surveyor_ref
		FROM qnm.emea_liability_exclusion WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityExclusionByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityExclusion
	for rows.Next() {
		var r EmeaLiabilityExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.LiabilityRef, &r.ReserveAmount, &r.CargoClass, &r.Remarks, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

