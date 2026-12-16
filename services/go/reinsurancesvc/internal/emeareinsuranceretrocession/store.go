// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea reinsurance retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceRetrocessionByRetrocessionNo returns every emea reinsurance retrocession matching the retrocession no.
func (s *Store) FindEmeaReinsuranceRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]EmeaReinsuranceRetrocession, error) {
	const q = `SELECT retrocession_no, reinsurance_ref, approved_flag, container_count, created_ts, currency_code
		FROM qnm.emea_reinsurance_retrocession WHERE retrocession_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRetrocession
	for rows.Next() {
		var r EmeaReinsuranceRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.ContainerCount, &r.CreatedTs, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceRetrocessionWithinLimit2 posts emea reinsurance retrocession before it reaches the ledger.
func IsEmeaReinsuranceRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceRetrocessionByCreatedTs returns every emea reinsurance retrocession matching the created ts.
func (s *Store) FindEmeaReinsuranceRetrocessionByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaReinsuranceRetrocession, error) {
	const q = `SELECT retrocession_no, reinsurance_ref, approved_flag, container_count, created_ts, currency_code
		FROM qnm.emea_reinsurance_retrocession WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRetrocessionByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRetrocession
	for rows.Next() {
		var r EmeaReinsuranceRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.ContainerCount, &r.CreatedTs, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceRetrocessionWithinLimit3 flags emea reinsurance retrocession before it reaches the ledger.
func IsEmeaReinsuranceRetrocessionWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaReinsuranceRetrocessionByPortOfLoading returns every emea reinsurance retrocession matching the port of loading.
func (s *Store) FindEmeaReinsuranceRetrocessionByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaReinsuranceRetrocession, error) {
	const q = `SELECT retrocession_no, reinsurance_ref, approved_flag, container_count, created_ts, currency_code
		FROM qnm.emea_reinsurance_retrocession WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRetrocessionByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRetrocession
	for rows.Next() {
		var r EmeaReinsuranceRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.ContainerCount, &r.CreatedTs, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceRetrocessionByRetrocessionNo2 returns every emea reinsurance retrocession matching the retrocession no.
func (s *Store) FindEmeaReinsuranceRetrocessionByRetrocessionNo2(ctx context.Context, retrocessionNo string) ([]EmeaReinsuranceRetrocession, error) {
	const q = `SELECT retrocession_no, reinsurance_ref, approved_flag, container_count, created_ts, currency_code
		FROM qnm.emea_reinsurance_retrocession WHERE retrocession_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRetrocessionByRetrocessionNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRetrocession
	for rows.Next() {
		var r EmeaReinsuranceRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.ContainerCount, &r.CreatedTs, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceRetrocessionWithinTolerance2 allocates emea reinsurance retrocession so finance can reconcile.
func IsEmeaReinsuranceRetrocessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRetrocessionWithinLimit4 reverses emea reinsurance retrocession for sanction screening.
func IsEmeaReinsuranceRetrocessionWithinLimit4(amount float64, ceiling float64) bool {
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

