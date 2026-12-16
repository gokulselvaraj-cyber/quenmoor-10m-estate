// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerExclusionByExclusionNo returns every emea broker exclusion matching the exclusion no.
func (s *Store) FindEmeaBrokerExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]EmeaBrokerExclusion, error) {
	const q = `SELECT exclusion_no, broker_ref, treaty_ref, container_count, rate_pct, contact_email
		FROM qnm.emea_broker_exclusion WHERE exclusion_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerExclusion
	for rows.Next() {
		var r EmeaBrokerExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.BrokerRef, &r.TreatyRef, &r.ContainerCount, &r.RatePct, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerExclusionByRatePct returns every emea broker exclusion matching the rate pct.
func (s *Store) FindEmeaBrokerExclusionByRatePct(ctx context.Context, ratePct float64) ([]EmeaBrokerExclusion, error) {
	const q = `SELECT exclusion_no, broker_ref, treaty_ref, container_count, rate_pct, contact_email
		FROM qnm.emea_broker_exclusion WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerExclusionByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerExclusion
	for rows.Next() {
		var r EmeaBrokerExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.BrokerRef, &r.TreatyRef, &r.ContainerCount, &r.RatePct, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerExclusionByTreatyRef returns every emea broker exclusion matching the treaty ref.
func (s *Store) FindEmeaBrokerExclusionByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaBrokerExclusion, error) {
	const q = `SELECT exclusion_no, broker_ref, treaty_ref, container_count, rate_pct, contact_email
		FROM qnm.emea_broker_exclusion WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerExclusionByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerExclusion
	for rows.Next() {
		var r EmeaBrokerExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.BrokerRef, &r.TreatyRef, &r.ContainerCount, &r.RatePct, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerExclusionWithinAuthority3 approves emea broker exclusion ahead of the audit cut-off.
func IsEmeaBrokerExclusionWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaBrokerExclusionByContactEmail returns every emea broker exclusion matching the contact email.
func (s *Store) FindEmeaBrokerExclusionByContactEmail(ctx context.Context, contactEmail string) ([]EmeaBrokerExclusion, error) {
	const q = `SELECT exclusion_no, broker_ref, treaty_ref, container_count, rate_pct, contact_email
		FROM qnm.emea_broker_exclusion WHERE contact_email = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerExclusionByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerExclusion
	for rows.Next() {
		var r EmeaBrokerExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.BrokerRef, &r.TreatyRef, &r.ContainerCount, &r.RatePct, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

