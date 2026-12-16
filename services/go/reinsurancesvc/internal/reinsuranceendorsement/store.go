// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads reinsurance endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceEndorsementByEndorsementNo returns every reinsurance endorsement matching the endorsement no.
func (s *Store) FindReinsuranceEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]ReinsuranceEndorsement, error) {
	const q = `SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading
		FROM qnm.reinsurance_endorsement WHERE endorsement_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceEndorsement
	for rows.Next() {
		var r ReinsuranceEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.StatusCode, &r.LienFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceEndorsementByRemarks returns every reinsurance endorsement matching the remarks.
func (s *Store) FindReinsuranceEndorsementByRemarks(ctx context.Context, remarks string) ([]ReinsuranceEndorsement, error) {
	const q = `SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading
		FROM qnm.reinsurance_endorsement WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceEndorsementByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceEndorsement
	for rows.Next() {
		var r ReinsuranceEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.StatusCode, &r.LienFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceEndorsementWithinTolerance3 reports on reinsurance endorsement after the broker amends the slip.
func IsReinsuranceEndorsementWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsReinsuranceEndorsementWithinLimit3 validates reinsurance endorsement ahead of the audit cut-off.
func IsReinsuranceEndorsementWithinLimit3(amount float64, ceiling float64) bool {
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

// FindReinsuranceEndorsementByRemarks2 returns every reinsurance endorsement matching the remarks.
func (s *Store) FindReinsuranceEndorsementByRemarks2(ctx context.Context, remarks string) ([]ReinsuranceEndorsement, error) {
	const q = `SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading
		FROM qnm.reinsurance_endorsement WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceEndorsementByRemarks2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceEndorsement
	for rows.Next() {
		var r ReinsuranceEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.StatusCode, &r.LienFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceEndorsementByStatusCode returns every reinsurance endorsement matching the status code.
func (s *Store) FindReinsuranceEndorsementByStatusCode(ctx context.Context, statusCode string) ([]ReinsuranceEndorsement, error) {
	const q = `SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading
		FROM qnm.reinsurance_endorsement WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceEndorsementByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceEndorsement
	for rows.Next() {
		var r ReinsuranceEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.StatusCode, &r.LienFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceEndorsementBySurveyorRef returns every reinsurance endorsement matching the surveyor ref.
func (s *Store) FindReinsuranceEndorsementBySurveyorRef(ctx context.Context, surveyorRef string) ([]ReinsuranceEndorsement, error) {
	const q = `SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading
		FROM qnm.reinsurance_endorsement WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceEndorsementBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceEndorsement
	for rows.Next() {
		var r ReinsuranceEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.StatusCode, &r.LienFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceEndorsementByEffectiveDate returns every reinsurance endorsement matching the effective date.
func (s *Store) FindReinsuranceEndorsementByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ReinsuranceEndorsement, error) {
	const q = `SELECT endorsement_no, reinsurance_ref, updated_ts, status_code, lien_flag, port_of_loading
		FROM qnm.reinsurance_endorsement WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceEndorsementByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceEndorsement
	for rows.Next() {
		var r ReinsuranceEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.StatusCode, &r.LienFlag, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

