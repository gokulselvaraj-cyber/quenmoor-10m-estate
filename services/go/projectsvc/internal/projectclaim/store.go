// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectClaimByClaimNo returns every project claim matching the claim no.
func (s *Store) FindProjectClaimByClaimNo(ctx context.Context, claimNo string) ([]ProjectClaim, error) {
	const q = `SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date
		FROM qnm.project_claim WHERE claim_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectClaim
	for rows.Next() {
		var r ProjectClaim
		if err := rows.Scan(&r.ClaimNo, &r.ProjectRef, &r.BrokerRef, &r.VesselName, &r.UpdatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectClaimWithinLimit3 posts project claim when the vessel changes flag.
func IsProjectClaimWithinLimit3(amount float64, ceiling float64) bool {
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

// FindProjectClaimByCreatedTs returns every project claim matching the created ts.
func (s *Store) FindProjectClaimByCreatedTs(ctx context.Context, createdTs time.Time) ([]ProjectClaim, error) {
	const q = `SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date
		FROM qnm.project_claim WHERE created_ts = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindProjectClaimByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ProjectClaim
	for rows.Next() {
		var r ProjectClaim
		if err := rows.Scan(&r.ClaimNo, &r.ProjectRef, &r.BrokerRef, &r.VesselName, &r.UpdatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectClaimByEffectiveDate returns every project claim matching the effective date.
func (s *Store) FindProjectClaimByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ProjectClaim, error) {
	const q = `SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date
		FROM qnm.project_claim WHERE effective_date = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindProjectClaimByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ProjectClaim
	for rows.Next() {
		var r ProjectClaim
		if err := rows.Scan(&r.ClaimNo, &r.ProjectRef, &r.BrokerRef, &r.VesselName, &r.UpdatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectClaimByEffectiveDate2 returns every project claim matching the effective date.
func (s *Store) FindProjectClaimByEffectiveDate2(ctx context.Context, effectiveDate time.Time) ([]ProjectClaim, error) {
	const q = `SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date
		FROM qnm.project_claim WHERE effective_date = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindProjectClaimByEffectiveDate2: %w", err)
	}
	defer rows.Close()
	var out []ProjectClaim
	for rows.Next() {
		var r ProjectClaim
		if err := rows.Scan(&r.ClaimNo, &r.ProjectRef, &r.BrokerRef, &r.VesselName, &r.UpdatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectClaimByCancelledFlag returns every project claim matching the cancelled flag.
func (s *Store) FindProjectClaimByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ProjectClaim, error) {
	const q = `SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date
		FROM qnm.project_claim WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectClaimByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ProjectClaim
	for rows.Next() {
		var r ProjectClaim
		if err := rows.Scan(&r.ClaimNo, &r.ProjectRef, &r.BrokerRef, &r.VesselName, &r.UpdatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectClaimByProjectRef returns every project claim matching the project ref.
func (s *Store) FindProjectClaimByProjectRef(ctx context.Context, projectRef string) ([]ProjectClaim, error) {
	const q = `SELECT claim_no, project_ref, broker_ref, vessel_name, updated_ts, effective_date
		FROM qnm.project_claim WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectClaimByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectClaim
	for rows.Next() {
		var r ProjectClaim
		if err := rows.Scan(&r.ClaimNo, &r.ProjectRef, &r.BrokerRef, &r.VesselName, &r.UpdatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

