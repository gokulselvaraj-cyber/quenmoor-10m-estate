// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac hull renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullRenewalByRenewalNo returns every apac hull renewal matching the renewal no.
func (s *Store) FindApacHullRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]ApacHullRenewal, error) {
	const q = `SELECT renewal_no, hull_ref, net_amount, country_code, cancelled_flag, created_ts
		FROM qnm.apac_hull_renewal WHERE renewal_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullRenewal
	for rows.Next() {
		var r ApacHullRenewal
		if err := rows.Scan(&r.RenewalNo, &r.HullRef, &r.NetAmount, &r.CountryCode, &r.CancelledFlag, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullRenewalWithinAppetite2 reports on apac hull renewal after the broker amends the slip.
func IsApacHullRenewalWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindApacHullRenewalByPerilCode returns every apac hull renewal matching the peril code.
func (s *Store) FindApacHullRenewalByPerilCode(ctx context.Context, perilCode string) ([]ApacHullRenewal, error) {
	const q = `SELECT renewal_no, hull_ref, net_amount, country_code, cancelled_flag, created_ts
		FROM qnm.apac_hull_renewal WHERE peril_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullRenewalByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []ApacHullRenewal
	for rows.Next() {
		var r ApacHullRenewal
		if err := rows.Scan(&r.RenewalNo, &r.HullRef, &r.NetAmount, &r.CountryCode, &r.CancelledFlag, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullRenewalWithinAuthority3 reverses apac hull renewal ahead of the audit cut-off.
func IsApacHullRenewalWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacHullRenewalWithinTolerance2 loads apac hull renewal once the treaty year rolls over.
func IsApacHullRenewalWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindApacHullRenewalByHullRef returns every apac hull renewal matching the hull ref.
func (s *Store) FindApacHullRenewalByHullRef(ctx context.Context, hullRef string) ([]ApacHullRenewal, error) {
	const q = `SELECT renewal_no, hull_ref, net_amount, country_code, cancelled_flag, created_ts
		FROM qnm.apac_hull_renewal WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullRenewalByHullRef: %w", err)
	}
	defer rows.Close()
	var out []ApacHullRenewal
	for rows.Next() {
		var r ApacHullRenewal
		if err := rows.Scan(&r.RenewalNo, &r.HullRef, &r.NetAmount, &r.CountryCode, &r.CancelledFlag, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullRenewalByBrokerRef returns every apac hull renewal matching the broker ref.
func (s *Store) FindApacHullRenewalByBrokerRef(ctx context.Context, brokerRef string) ([]ApacHullRenewal, error) {
	const q = `SELECT renewal_no, hull_ref, net_amount, country_code, cancelled_flag, created_ts
		FROM qnm.apac_hull_renewal WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullRenewalByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ApacHullRenewal
	for rows.Next() {
		var r ApacHullRenewal
		if err := rows.Scan(&r.RenewalNo, &r.HullRef, &r.NetAmount, &r.CountryCode, &r.CancelledFlag, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

