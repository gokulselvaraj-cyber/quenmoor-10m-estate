// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac project claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacProjectClaimByClaimNo returns every apac project claim matching the claim no.
func (s *Store) FindApacProjectClaimByClaimNo(ctx context.Context, claimNo string) ([]ApacProjectClaim, error) {
	const q = `SELECT claim_no, project_ref, effective_date, voyage_ref, line_count, created_ts
		FROM qnm.apac_project_claim WHERE claim_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectClaim
	for rows.Next() {
		var r ApacProjectClaim
		if err := rows.Scan(&r.ClaimNo, &r.ProjectRef, &r.EffectiveDate, &r.VoyageRef, &r.LineCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectClaimWithinAuthority2 extracts apac project claim before it reaches the ledger.
func IsApacProjectClaimWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsApacProjectClaimWithinTolerance2 approves apac project claim after the broker amends the slip.
func IsApacProjectClaimWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacProjectClaimWithinAuthority3 reverses apac project claim when the vessel changes flag.
func IsApacProjectClaimWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindApacProjectClaimByExpiryDate returns every apac project claim matching the expiry date.
func (s *Store) FindApacProjectClaimByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ApacProjectClaim, error) {
	const q = `SELECT claim_no, project_ref, effective_date, voyage_ref, line_count, created_ts
		FROM qnm.apac_project_claim WHERE expiry_date = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectClaimByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectClaim
	for rows.Next() {
		var r ApacProjectClaim
		if err := rows.Scan(&r.ClaimNo, &r.ProjectRef, &r.EffectiveDate, &r.VoyageRef, &r.LineCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectClaimByEffectiveDate returns every apac project claim matching the effective date.
func (s *Store) FindApacProjectClaimByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ApacProjectClaim, error) {
	const q = `SELECT claim_no, project_ref, effective_date, voyage_ref, line_count, created_ts
		FROM qnm.apac_project_claim WHERE effective_date = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectClaimByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectClaim
	for rows.Next() {
		var r ApacProjectClaim
		if err := rows.Scan(&r.ClaimNo, &r.ProjectRef, &r.EffectiveDate, &r.VoyageRef, &r.LineCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

