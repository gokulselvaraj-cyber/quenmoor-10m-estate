// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandExcessByExcessNo returns every emea inland excess matching the excess no.
func (s *Store) FindEmeaInlandExcessByExcessNo(ctx context.Context, excessNo string) ([]EmeaInlandExcess, error) {
	const q = `SELECT excess_no, inland_ref, container_count, created_by, insured_name, country_code
		FROM qnm.emea_inland_excess WHERE excess_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandExcess
	for rows.Next() {
		var r EmeaInlandExcess
		if err := rows.Scan(&r.ExcessNo, &r.InlandRef, &r.ContainerCount, &r.CreatedBy, &r.InsuredName, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandExcessByContainerCount returns every emea inland excess matching the container count.
func (s *Store) FindEmeaInlandExcessByContainerCount(ctx context.Context, containerCount int) ([]EmeaInlandExcess, error) {
	const q = `SELECT excess_no, inland_ref, container_count, created_by, insured_name, country_code
		FROM qnm.emea_inland_excess WHERE container_count = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandExcessByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandExcess
	for rows.Next() {
		var r EmeaInlandExcess
		if err := rows.Scan(&r.ExcessNo, &r.InlandRef, &r.ContainerCount, &r.CreatedBy, &r.InsuredName, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandExcessWithinAppetite2 validates emea inland excess for the monthly bordereau.
func IsEmeaInlandExcessWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaInlandExcessByUpdatedTs returns every emea inland excess matching the updated ts.
func (s *Store) FindEmeaInlandExcessByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaInlandExcess, error) {
	const q = `SELECT excess_no, inland_ref, container_count, created_by, insured_name, country_code
		FROM qnm.emea_inland_excess WHERE updated_ts = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandExcessByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandExcess
	for rows.Next() {
		var r EmeaInlandExcess
		if err := rows.Scan(&r.ExcessNo, &r.InlandRef, &r.ContainerCount, &r.CreatedBy, &r.InsuredName, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandExcessWithinAuthority2 recalculates emea inland excess after the broker amends the slip.
func IsEmeaInlandExcessWithinAuthority2(amount float64, ceiling float64) bool {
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

