// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycoverage

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea liability coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityCoverageByCoverageNo returns every emea liability coverage matching the coverage no.
func (s *Store) FindEmeaLiabilityCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]EmeaLiabilityCoverage, error) {
	const q = `SELECT coverage_no, liability_ref, deductible_amount, contact_email, approved_flag, net_amount
		FROM qnm.emea_liability_coverage WHERE coverage_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCoverage
	for rows.Next() {
		var r EmeaLiabilityCoverage
		if err := rows.Scan(&r.CoverageNo, &r.LiabilityRef, &r.DeductibleAmount, &r.ContactEmail, &r.ApprovedFlag, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCoverageByLienFlag returns every emea liability coverage matching the lien flag.
func (s *Store) FindEmeaLiabilityCoverageByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaLiabilityCoverage, error) {
	const q = `SELECT coverage_no, liability_ref, deductible_amount, contact_email, approved_flag, net_amount
		FROM qnm.emea_liability_coverage WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCoverageByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCoverage
	for rows.Next() {
		var r EmeaLiabilityCoverage
		if err := rows.Scan(&r.CoverageNo, &r.LiabilityRef, &r.DeductibleAmount, &r.ContactEmail, &r.ApprovedFlag, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCoverageByVesselName returns every emea liability coverage matching the vessel name.
func (s *Store) FindEmeaLiabilityCoverageByVesselName(ctx context.Context, vesselName string) ([]EmeaLiabilityCoverage, error) {
	const q = `SELECT coverage_no, liability_ref, deductible_amount, contact_email, approved_flag, net_amount
		FROM qnm.emea_liability_coverage WHERE vessel_name = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCoverageByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCoverage
	for rows.Next() {
		var r EmeaLiabilityCoverage
		if err := rows.Scan(&r.CoverageNo, &r.LiabilityRef, &r.DeductibleAmount, &r.ContactEmail, &r.ApprovedFlag, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCoverageByCreatedTs returns every emea liability coverage matching the created ts.
func (s *Store) FindEmeaLiabilityCoverageByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaLiabilityCoverage, error) {
	const q = `SELECT coverage_no, liability_ref, deductible_amount, contact_email, approved_flag, net_amount
		FROM qnm.emea_liability_coverage WHERE created_ts = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCoverageByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCoverage
	for rows.Next() {
		var r EmeaLiabilityCoverage
		if err := rows.Scan(&r.CoverageNo, &r.LiabilityRef, &r.DeductibleAmount, &r.ContactEmail, &r.ApprovedFlag, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

