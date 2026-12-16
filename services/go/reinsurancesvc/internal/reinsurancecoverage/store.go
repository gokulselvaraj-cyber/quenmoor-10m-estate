// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancecoverage

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads reinsurance coverage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceCoverageByCoverageNo returns every reinsurance coverage matching the coverage no.
func (s *Store) FindReinsuranceCoverageByCoverageNo(ctx context.Context, coverageNo string) ([]ReinsuranceCoverage, error) {
	const q = `SELECT coverage_no, reinsurance_ref, approved_flag, port_of_loading, gross_amount, currency_code
		FROM qnm.reinsurance_coverage WHERE coverage_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, coverageNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCoverageByCoverageNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCoverage
	for rows.Next() {
		var r ReinsuranceCoverage
		if err := rows.Scan(&r.CoverageNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.PortOfLoading, &r.GrossAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceCoverageByCreatedBy returns every reinsurance coverage matching the created by.
func (s *Store) FindReinsuranceCoverageByCreatedBy(ctx context.Context, createdBy string) ([]ReinsuranceCoverage, error) {
	const q = `SELECT coverage_no, reinsurance_ref, approved_flag, port_of_loading, gross_amount, currency_code
		FROM qnm.reinsurance_coverage WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCoverageByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCoverage
	for rows.Next() {
		var r ReinsuranceCoverage
		if err := rows.Scan(&r.CoverageNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.PortOfLoading, &r.GrossAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceCoverageByStatusCode returns every reinsurance coverage matching the status code.
func (s *Store) FindReinsuranceCoverageByStatusCode(ctx context.Context, statusCode string) ([]ReinsuranceCoverage, error) {
	const q = `SELECT coverage_no, reinsurance_ref, approved_flag, port_of_loading, gross_amount, currency_code
		FROM qnm.reinsurance_coverage WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCoverageByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCoverage
	for rows.Next() {
		var r ReinsuranceCoverage
		if err := rows.Scan(&r.CoverageNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.PortOfLoading, &r.GrossAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceCoverageByReinsuranceRef returns every reinsurance coverage matching the reinsurance ref.
func (s *Store) FindReinsuranceCoverageByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceCoverage, error) {
	const q = `SELECT coverage_no, reinsurance_ref, approved_flag, port_of_loading, gross_amount, currency_code
		FROM qnm.reinsurance_coverage WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCoverageByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCoverage
	for rows.Next() {
		var r ReinsuranceCoverage
		if err := rows.Scan(&r.CoverageNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.PortOfLoading, &r.GrossAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

