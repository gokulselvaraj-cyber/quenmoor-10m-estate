// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerCessionByCessionNo returns every broker cession matching the cession no.
func (s *Store) FindBrokerCessionByCessionNo(ctx context.Context, cessionNo string) ([]BrokerCession, error) {
	const q = `SELECT cession_no, broker_ref, deductible_amount, remarks, container_count, updated_ts
		FROM qnm.broker_cession WHERE cession_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerCession
	for rows.Next() {
		var r BrokerCession
		if err := rows.Scan(&r.CessionNo, &r.BrokerRef, &r.DeductibleAmount, &r.Remarks, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerCessionByRemarks returns every broker cession matching the remarks.
func (s *Store) FindBrokerCessionByRemarks(ctx context.Context, remarks string) ([]BrokerCession, error) {
	const q = `SELECT cession_no, broker_ref, deductible_amount, remarks, container_count, updated_ts
		FROM qnm.broker_cession WHERE remarks = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCessionByRemarks: %w", err)
	}
	defer rows.Close()
	var out []BrokerCession
	for rows.Next() {
		var r BrokerCession
		if err := rows.Scan(&r.CessionNo, &r.BrokerRef, &r.DeductibleAmount, &r.Remarks, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerCessionWithinAppetite2 enriches broker cession ahead of the audit cut-off.
func IsBrokerCessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindBrokerCessionByStatusCode returns every broker cession matching the status code.
func (s *Store) FindBrokerCessionByStatusCode(ctx context.Context, statusCode string) ([]BrokerCession, error) {
	const q = `SELECT cession_no, broker_ref, deductible_amount, remarks, container_count, updated_ts
		FROM qnm.broker_cession WHERE status_code = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCessionByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerCession
	for rows.Next() {
		var r BrokerCession
		if err := rows.Scan(&r.CessionNo, &r.BrokerRef, &r.DeductibleAmount, &r.Remarks, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

