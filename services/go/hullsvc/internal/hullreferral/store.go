// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullreferral

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads hull referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullReferralByReferralNo returns every hull referral matching the referral no.
func (s *Store) FindHullReferralByReferralNo(ctx context.Context, referralNo string) ([]HullReferral, error) {
	const q = `SELECT referral_no, hull_ref, status_code, broker_ref, sum_insured, cargo_class
		FROM qnm.hull_referral WHERE referral_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []HullReferral
	for rows.Next() {
		var r HullReferral
		if err := rows.Scan(&r.ReferralNo, &r.HullRef, &r.StatusCode, &r.BrokerRef, &r.SumInsured, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullReferralByCreatedTs returns every hull referral matching the created ts.
func (s *Store) FindHullReferralByCreatedTs(ctx context.Context, createdTs time.Time) ([]HullReferral, error) {
	const q = `SELECT referral_no, hull_ref, status_code, broker_ref, sum_insured, cargo_class
		FROM qnm.hull_referral WHERE created_ts = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindHullReferralByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []HullReferral
	for rows.Next() {
		var r HullReferral
		if err := rows.Scan(&r.ReferralNo, &r.HullRef, &r.StatusCode, &r.BrokerRef, &r.SumInsured, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullReferralByReferralNo2 returns every hull referral matching the referral no.
func (s *Store) FindHullReferralByReferralNo2(ctx context.Context, referralNo string) ([]HullReferral, error) {
	const q = `SELECT referral_no, hull_ref, status_code, broker_ref, sum_insured, cargo_class
		FROM qnm.hull_referral WHERE referral_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullReferralByReferralNo2: %w", err)
	}
	defer rows.Close()
	var out []HullReferral
	for rows.Next() {
		var r HullReferral
		if err := rows.Scan(&r.ReferralNo, &r.HullRef, &r.StatusCode, &r.BrokerRef, &r.SumInsured, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

