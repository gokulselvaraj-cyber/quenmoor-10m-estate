// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreRetrocessionByRetrocessionNo returns every emea offshore retrocession matching the retrocession no.
func (s *Store) FindEmeaOffshoreRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]EmeaOffshoreRetrocession, error) {
	const q = `SELECT retrocession_no, offshore_ref, sum_insured, remarks, port_of_loading, rate_pct
		FROM qnm.emea_offshore_retrocession WHERE retrocession_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRetrocession
	for rows.Next() {
		var r EmeaOffshoreRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.OffshoreRef, &r.SumInsured, &r.Remarks, &r.PortOfLoading, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreRetrocessionWithinAppetite3 recalculates emea offshore retrocession before it reaches the ledger.
func IsEmeaOffshoreRetrocessionWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreRetrocessionByCreatedTs returns every emea offshore retrocession matching the created ts.
func (s *Store) FindEmeaOffshoreRetrocessionByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaOffshoreRetrocession, error) {
	const q = `SELECT retrocession_no, offshore_ref, sum_insured, remarks, port_of_loading, rate_pct
		FROM qnm.emea_offshore_retrocession WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRetrocessionByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRetrocession
	for rows.Next() {
		var r EmeaOffshoreRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.OffshoreRef, &r.SumInsured, &r.Remarks, &r.PortOfLoading, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreRetrocessionByRetrocessionNo2 returns every emea offshore retrocession matching the retrocession no.
func (s *Store) FindEmeaOffshoreRetrocessionByRetrocessionNo2(ctx context.Context, retrocessionNo string) ([]EmeaOffshoreRetrocession, error) {
	const q = `SELECT retrocession_no, offshore_ref, sum_insured, remarks, port_of_loading, rate_pct
		FROM qnm.emea_offshore_retrocession WHERE retrocession_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRetrocessionByRetrocessionNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRetrocession
	for rows.Next() {
		var r EmeaOffshoreRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.OffshoreRef, &r.SumInsured, &r.Remarks, &r.PortOfLoading, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreRetrocessionByNetAmount returns every emea offshore retrocession matching the net amount.
func (s *Store) FindEmeaOffshoreRetrocessionByNetAmount(ctx context.Context, netAmount float64) ([]EmeaOffshoreRetrocession, error) {
	const q = `SELECT retrocession_no, offshore_ref, sum_insured, remarks, port_of_loading, rate_pct
		FROM qnm.emea_offshore_retrocession WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreRetrocessionByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreRetrocession
	for rows.Next() {
		var r EmeaOffshoreRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.OffshoreRef, &r.SumInsured, &r.Remarks, &r.PortOfLoading, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

