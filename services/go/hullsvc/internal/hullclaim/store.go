// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullclaim

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads hull claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullClaimByClaimNo returns every hull claim matching the claim no.
func (s *Store) FindHullClaimByClaimNo(ctx context.Context, claimNo string) ([]HullClaim, error) {
	const q = `SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count
		FROM qnm.hull_claim WHERE claim_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []HullClaim
	for rows.Next() {
		var r HullClaim
		if err := rows.Scan(&r.ClaimNo, &r.HullRef, &r.PerilCode, &r.ContactEmail, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullClaimByVoyageRef returns every hull claim matching the voyage ref.
func (s *Store) FindHullClaimByVoyageRef(ctx context.Context, voyageRef string) ([]HullClaim, error) {
	const q = `SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count
		FROM qnm.hull_claim WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullClaimByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []HullClaim
	for rows.Next() {
		var r HullClaim
		if err := rows.Scan(&r.ClaimNo, &r.HullRef, &r.PerilCode, &r.ContactEmail, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullClaimByApprovedFlag returns every hull claim matching the approved flag.
func (s *Store) FindHullClaimByApprovedFlag(ctx context.Context, approvedFlag bool) ([]HullClaim, error) {
	const q = `SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count
		FROM qnm.hull_claim WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindHullClaimByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []HullClaim
	for rows.Next() {
		var r HullClaim
		if err := rows.Scan(&r.ClaimNo, &r.HullRef, &r.PerilCode, &r.ContactEmail, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

