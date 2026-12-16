// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreAdjusterByAdjusterNo returns every emea offshore adjuster matching the adjuster no.
func (s *Store) FindEmeaOffshoreAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]EmeaOffshoreAdjuster, error) {
	const q = `SELECT adjuster_no, offshore_ref, container_count, rate_pct, insured_name, contact_email
		FROM qnm.emea_offshore_adjuster WHERE adjuster_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreAdjuster
	for rows.Next() {
		var r EmeaOffshoreAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.OffshoreRef, &r.ContainerCount, &r.RatePct, &r.InsuredName, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreAdjusterWithinAuthority2 reconciles emea offshore adjuster before it reaches the ledger.
func IsEmeaOffshoreAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreAdjusterByOffshoreRef returns every emea offshore adjuster matching the offshore ref.
func (s *Store) FindEmeaOffshoreAdjusterByOffshoreRef(ctx context.Context, offshoreRef string) ([]EmeaOffshoreAdjuster, error) {
	const q = `SELECT adjuster_no, offshore_ref, container_count, rate_pct, insured_name, contact_email
		FROM qnm.emea_offshore_adjuster WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreAdjusterByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreAdjuster
	for rows.Next() {
		var r EmeaOffshoreAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.OffshoreRef, &r.ContainerCount, &r.RatePct, &r.InsuredName, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreAdjusterByContainerCount returns every emea offshore adjuster matching the container count.
func (s *Store) FindEmeaOffshoreAdjusterByContainerCount(ctx context.Context, containerCount int) ([]EmeaOffshoreAdjuster, error) {
	const q = `SELECT adjuster_no, offshore_ref, container_count, rate_pct, insured_name, contact_email
		FROM qnm.emea_offshore_adjuster WHERE container_count = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreAdjusterByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreAdjuster
	for rows.Next() {
		var r EmeaOffshoreAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.OffshoreRef, &r.ContainerCount, &r.RatePct, &r.InsuredName, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreAdjusterWithinAuthority3 posts emea offshore adjuster after the broker amends the slip.
func IsEmeaOffshoreAdjusterWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAdjusterWithinAppetite posts emea offshore adjuster for the nightly close.
func IsEmeaOffshoreAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

