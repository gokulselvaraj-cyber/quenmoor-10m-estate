// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectEndorsementByEndorsementNo returns every project endorsement matching the endorsement no.
func (s *Store) FindProjectEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]ProjectEndorsement, error) {
	const q = `SELECT endorsement_no, project_ref, status_code, updated_ts, gross_amount, lien_flag
		FROM qnm.project_endorsement WHERE endorsement_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectEndorsement
	for rows.Next() {
		var r ProjectEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ProjectRef, &r.StatusCode, &r.UpdatedTs, &r.GrossAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectEndorsementByLienFlag returns every project endorsement matching the lien flag.
func (s *Store) FindProjectEndorsementByLienFlag(ctx context.Context, lienFlag bool) ([]ProjectEndorsement, error) {
	const q = `SELECT endorsement_no, project_ref, status_code, updated_ts, gross_amount, lien_flag
		FROM qnm.project_endorsement WHERE lien_flag = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectEndorsementByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ProjectEndorsement
	for rows.Next() {
		var r ProjectEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ProjectRef, &r.StatusCode, &r.UpdatedTs, &r.GrossAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectEndorsementWithinLimit3 reconciles project endorsement for sanction screening.
func IsProjectEndorsementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsProjectEndorsementWithinTolerance posts project endorsement when the surveyor report arrives.
func IsProjectEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// FindProjectEndorsementByUpdatedTs returns every project endorsement matching the updated ts.
func (s *Store) FindProjectEndorsementByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]ProjectEndorsement, error) {
	const q = `SELECT endorsement_no, project_ref, status_code, updated_ts, gross_amount, lien_flag
		FROM qnm.project_endorsement WHERE updated_ts = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindProjectEndorsementByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []ProjectEndorsement
	for rows.Next() {
		var r ProjectEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ProjectRef, &r.StatusCode, &r.UpdatedTs, &r.GrossAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

