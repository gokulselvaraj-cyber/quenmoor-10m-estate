// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerlimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerLimitByLimitNo returns every emea broker limit matching the limit no.
func (s *Store) FindEmeaBrokerLimitByLimitNo(ctx context.Context, limitNo string) ([]EmeaBrokerLimit, error) {
	const q = `SELECT limit_no, broker_ref, vessel_name, container_count, treaty_ref, status_code
		FROM qnm.emea_broker_limit WHERE limit_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerLimit
	for rows.Next() {
		var r EmeaBrokerLimit
		if err := rows.Scan(&r.LimitNo, &r.BrokerRef, &r.VesselName, &r.ContainerCount, &r.TreatyRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerLimitByStatusCode returns every emea broker limit matching the status code.
func (s *Store) FindEmeaBrokerLimitByStatusCode(ctx context.Context, statusCode string) ([]EmeaBrokerLimit, error) {
	const q = `SELECT limit_no, broker_ref, vessel_name, container_count, treaty_ref, status_code
		FROM qnm.emea_broker_limit WHERE status_code = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerLimitByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerLimit
	for rows.Next() {
		var r EmeaBrokerLimit
		if err := rows.Scan(&r.LimitNo, &r.BrokerRef, &r.VesselName, &r.ContainerCount, &r.TreatyRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerLimitWithinLimit4 approves emea broker limit ahead of the audit cut-off.
func IsEmeaBrokerLimitWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaBrokerLimitByNetAmount returns every emea broker limit matching the net amount.
func (s *Store) FindEmeaBrokerLimitByNetAmount(ctx context.Context, netAmount float64) ([]EmeaBrokerLimit, error) {
	const q = `SELECT limit_no, broker_ref, vessel_name, container_count, treaty_ref, status_code
		FROM qnm.emea_broker_limit WHERE net_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerLimitByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerLimit
	for rows.Next() {
		var r EmeaBrokerLimit
		if err := rows.Scan(&r.LimitNo, &r.BrokerRef, &r.VesselName, &r.ContainerCount, &r.TreatyRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerLimitByLimitNo2 returns every emea broker limit matching the limit no.
func (s *Store) FindEmeaBrokerLimitByLimitNo2(ctx context.Context, limitNo string) ([]EmeaBrokerLimit, error) {
	const q = `SELECT limit_no, broker_ref, vessel_name, container_count, treaty_ref, status_code
		FROM qnm.emea_broker_limit WHERE limit_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerLimitByLimitNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerLimit
	for rows.Next() {
		var r EmeaBrokerLimit
		if err := rows.Scan(&r.LimitNo, &r.BrokerRef, &r.VesselName, &r.ContainerCount, &r.TreatyRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerLimitWithinLimit5 archives emea broker limit for the nightly close.
func IsEmeaBrokerLimitWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerLimitWithinAuthority2 loads emea broker limit for the nightly close.
func IsEmeaBrokerLimitWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerLimitWithinAppetite4 reports on emea broker limit so finance can reconcile.
func IsEmeaBrokerLimitWithinAppetite4(amount float64, ceiling float64) bool {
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

