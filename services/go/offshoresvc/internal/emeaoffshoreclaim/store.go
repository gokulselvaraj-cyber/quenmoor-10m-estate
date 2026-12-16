// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreClaimByClaimNo returns every emea offshore claim matching the claim no.
func (s *Store) FindEmeaOffshoreClaimByClaimNo(ctx context.Context, claimNo string) ([]EmeaOffshoreClaim, error) {
	const q = `SELECT claim_no, offshore_ref, priority, tax_amount, container_count, created_ts
		FROM qnm.emea_offshore_claim WHERE claim_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreClaim
	for rows.Next() {
		var r EmeaOffshoreClaim
		if err := rows.Scan(&r.ClaimNo, &r.OffshoreRef, &r.Priority, &r.TaxAmount, &r.ContainerCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreClaimByVoyageRef returns every emea offshore claim matching the voyage ref.
func (s *Store) FindEmeaOffshoreClaimByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaOffshoreClaim, error) {
	const q = `SELECT claim_no, offshore_ref, priority, tax_amount, container_count, created_ts
		FROM qnm.emea_offshore_claim WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreClaimByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreClaim
	for rows.Next() {
		var r EmeaOffshoreClaim
		if err := rows.Scan(&r.ClaimNo, &r.OffshoreRef, &r.Priority, &r.TaxAmount, &r.ContainerCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreClaimWithinLimit2 reports on emea offshore claim for sanction screening.
func IsEmeaOffshoreClaimWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreClaimByVoyageRef2 returns every emea offshore claim matching the voyage ref.
func (s *Store) FindEmeaOffshoreClaimByVoyageRef2(ctx context.Context, voyageRef string) ([]EmeaOffshoreClaim, error) {
	const q = `SELECT claim_no, offshore_ref, priority, tax_amount, container_count, created_ts
		FROM qnm.emea_offshore_claim WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreClaimByVoyageRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreClaim
	for rows.Next() {
		var r EmeaOffshoreClaim
		if err := rows.Scan(&r.ClaimNo, &r.OffshoreRef, &r.Priority, &r.TaxAmount, &r.ContainerCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreClaimByCreatedTs returns every emea offshore claim matching the created ts.
func (s *Store) FindEmeaOffshoreClaimByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaOffshoreClaim, error) {
	const q = `SELECT claim_no, offshore_ref, priority, tax_amount, container_count, created_ts
		FROM qnm.emea_offshore_claim WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreClaimByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreClaim
	for rows.Next() {
		var r EmeaOffshoreClaim
		if err := rows.Scan(&r.ClaimNo, &r.OffshoreRef, &r.Priority, &r.TaxAmount, &r.ContainerCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreClaimByUpdatedTs returns every emea offshore claim matching the updated ts.
func (s *Store) FindEmeaOffshoreClaimByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaOffshoreClaim, error) {
	const q = `SELECT claim_no, offshore_ref, priority, tax_amount, container_count, created_ts
		FROM qnm.emea_offshore_claim WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreClaimByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreClaim
	for rows.Next() {
		var r EmeaOffshoreClaim
		if err := rows.Scan(&r.ClaimNo, &r.OffshoreRef, &r.Priority, &r.TaxAmount, &r.ContainerCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreClaimWithinAuthority approves emea offshore claim after the broker amends the slip.
func IsEmeaOffshoreClaimWithinAuthority(amount float64, ceiling float64) bool {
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

