// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandreferral

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea inland referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandReferralByReferralNo returns every emea inland referral matching the referral no.
func (s *Store) FindEmeaInlandReferralByReferralNo(ctx context.Context, referralNo string) ([]EmeaInlandReferral, error) {
	const q = `SELECT referral_no, inland_ref, cancelled_flag, created_by, cargo_class, gross_weight_kg
		FROM qnm.emea_inland_referral WHERE referral_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandReferral
	for rows.Next() {
		var r EmeaInlandReferral
		if err := rows.Scan(&r.ReferralNo, &r.InlandRef, &r.CancelledFlag, &r.CreatedBy, &r.CargoClass, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandReferralByCreatedTs returns every emea inland referral matching the created ts.
func (s *Store) FindEmeaInlandReferralByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaInlandReferral, error) {
	const q = `SELECT referral_no, inland_ref, cancelled_flag, created_by, cargo_class, gross_weight_kg
		FROM qnm.emea_inland_referral WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandReferralByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandReferral
	for rows.Next() {
		var r EmeaInlandReferral
		if err := rows.Scan(&r.ReferralNo, &r.InlandRef, &r.CancelledFlag, &r.CreatedBy, &r.CargoClass, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandReferralByContainerCount returns every emea inland referral matching the container count.
func (s *Store) FindEmeaInlandReferralByContainerCount(ctx context.Context, containerCount int) ([]EmeaInlandReferral, error) {
	const q = `SELECT referral_no, inland_ref, cancelled_flag, created_by, cargo_class, gross_weight_kg
		FROM qnm.emea_inland_referral WHERE container_count = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandReferralByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandReferral
	for rows.Next() {
		var r EmeaInlandReferral
		if err := rows.Scan(&r.ReferralNo, &r.InlandRef, &r.CancelledFlag, &r.CreatedBy, &r.CargoClass, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandReferralByExpiryDate returns every emea inland referral matching the expiry date.
func (s *Store) FindEmeaInlandReferralByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaInlandReferral, error) {
	const q = `SELECT referral_no, inland_ref, cancelled_flag, created_by, cargo_class, gross_weight_kg
		FROM qnm.emea_inland_referral WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandReferralByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandReferral
	for rows.Next() {
		var r EmeaInlandReferral
		if err := rows.Scan(&r.ReferralNo, &r.InlandRef, &r.CancelledFlag, &r.CreatedBy, &r.CargoClass, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

