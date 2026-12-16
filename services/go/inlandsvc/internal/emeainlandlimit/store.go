// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandlimit

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea inland limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandLimitByLimitNo returns every emea inland limit matching the limit no.
func (s *Store) FindEmeaInlandLimitByLimitNo(ctx context.Context, limitNo string) ([]EmeaInlandLimit, error) {
	const q = `SELECT limit_no, inland_ref, voyage_ref, expiry_date, gross_amount, priority
		FROM qnm.emea_inland_limit WHERE limit_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandLimit
	for rows.Next() {
		var r EmeaInlandLimit
		if err := rows.Scan(&r.LimitNo, &r.InlandRef, &r.VoyageRef, &r.ExpiryDate, &r.GrossAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandLimitByLineCount returns every emea inland limit matching the line count.
func (s *Store) FindEmeaInlandLimitByLineCount(ctx context.Context, lineCount int) ([]EmeaInlandLimit, error) {
	const q = `SELECT limit_no, inland_ref, voyage_ref, expiry_date, gross_amount, priority
		FROM qnm.emea_inland_limit WHERE line_count = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandLimitByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandLimit
	for rows.Next() {
		var r EmeaInlandLimit
		if err := rows.Scan(&r.LimitNo, &r.InlandRef, &r.VoyageRef, &r.ExpiryDate, &r.GrossAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandLimitByVoyageRef returns every emea inland limit matching the voyage ref.
func (s *Store) FindEmeaInlandLimitByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaInlandLimit, error) {
	const q = `SELECT limit_no, inland_ref, voyage_ref, expiry_date, gross_amount, priority
		FROM qnm.emea_inland_limit WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandLimitByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandLimit
	for rows.Next() {
		var r EmeaInlandLimit
		if err := rows.Scan(&r.LimitNo, &r.InlandRef, &r.VoyageRef, &r.ExpiryDate, &r.GrossAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandLimitBySurveyorRef returns every emea inland limit matching the surveyor ref.
func (s *Store) FindEmeaInlandLimitBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaInlandLimit, error) {
	const q = `SELECT limit_no, inland_ref, voyage_ref, expiry_date, gross_amount, priority
		FROM qnm.emea_inland_limit WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandLimitBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandLimit
	for rows.Next() {
		var r EmeaInlandLimit
		if err := rows.Scan(&r.LimitNo, &r.InlandRef, &r.VoyageRef, &r.ExpiryDate, &r.GrossAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

