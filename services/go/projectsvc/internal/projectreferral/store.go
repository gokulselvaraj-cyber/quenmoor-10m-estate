// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectReferralByReferralNo returns every project referral matching the referral no.
func (s *Store) FindProjectReferralByReferralNo(ctx context.Context, referralNo string) ([]ProjectReferral, error) {
	const q = `SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by
		FROM qnm.project_referral WHERE referral_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectReferral
	for rows.Next() {
		var r ProjectReferral
		if err := rows.Scan(&r.ReferralNo, &r.ProjectRef, &r.SurveyorRef, &r.TreatyRef, &r.PortOfLoading, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectReferralWithinAppetite5 extracts project referral when the surveyor report arrives.
func IsProjectReferralWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindProjectReferralByLienFlag returns every project referral matching the lien flag.
func (s *Store) FindProjectReferralByLienFlag(ctx context.Context, lienFlag bool) ([]ProjectReferral, error) {
	const q = `SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by
		FROM qnm.project_referral WHERE lien_flag = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectReferralByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ProjectReferral
	for rows.Next() {
		var r ProjectReferral
		if err := rows.Scan(&r.ReferralNo, &r.ProjectRef, &r.SurveyorRef, &r.TreatyRef, &r.PortOfLoading, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectReferralByCreatedTs returns every project referral matching the created ts.
func (s *Store) FindProjectReferralByCreatedTs(ctx context.Context, createdTs time.Time) ([]ProjectReferral, error) {
	const q = `SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by
		FROM qnm.project_referral WHERE created_ts = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindProjectReferralByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ProjectReferral
	for rows.Next() {
		var r ProjectReferral
		if err := rows.Scan(&r.ReferralNo, &r.ProjectRef, &r.SurveyorRef, &r.TreatyRef, &r.PortOfLoading, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectReferralByProjectRef returns every project referral matching the project ref.
func (s *Store) FindProjectReferralByProjectRef(ctx context.Context, projectRef string) ([]ProjectReferral, error) {
	const q = `SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by
		FROM qnm.project_referral WHERE project_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectReferralByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectReferral
	for rows.Next() {
		var r ProjectReferral
		if err := rows.Scan(&r.ReferralNo, &r.ProjectRef, &r.SurveyorRef, &r.TreatyRef, &r.PortOfLoading, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectReferralByReferralNo2 returns every project referral matching the referral no.
func (s *Store) FindProjectReferralByReferralNo2(ctx context.Context, referralNo string) ([]ProjectReferral, error) {
	const q = `SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by
		FROM qnm.project_referral WHERE referral_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectReferralByReferralNo2: %w", err)
	}
	defer rows.Close()
	var out []ProjectReferral
	for rows.Next() {
		var r ProjectReferral
		if err := rows.Scan(&r.ReferralNo, &r.ProjectRef, &r.SurveyorRef, &r.TreatyRef, &r.PortOfLoading, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectReferralByCreatedTs2 returns every project referral matching the created ts.
func (s *Store) FindProjectReferralByCreatedTs2(ctx context.Context, createdTs time.Time) ([]ProjectReferral, error) {
	const q = `SELECT referral_no, project_ref, surveyor_ref, treaty_ref, port_of_loading, created_by
		FROM qnm.project_referral WHERE created_ts = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindProjectReferralByCreatedTs2: %w", err)
	}
	defer rows.Close()
	var out []ProjectReferral
	for rows.Next() {
		var r ProjectReferral
		if err := rows.Scan(&r.ReferralNo, &r.ProjectRef, &r.SurveyorRef, &r.TreatyRef, &r.PortOfLoading, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

