// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea broker referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerReferralByReferralNo returns every emea broker referral matching the referral no.
func (s *Store) FindEmeaBrokerReferralByReferralNo(ctx context.Context, referralNo string) ([]EmeaBrokerReferral, error) {
	const q = `SELECT referral_no, broker_ref, voyage_ref, treaty_ref, lien_flag, tax_amount
		FROM qnm.emea_broker_referral WHERE referral_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerReferral
	for rows.Next() {
		var r EmeaBrokerReferral
		if err := rows.Scan(&r.ReferralNo, &r.BrokerRef, &r.VoyageRef, &r.TreatyRef, &r.LienFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerReferralByCreatedTs returns every emea broker referral matching the created ts.
func (s *Store) FindEmeaBrokerReferralByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaBrokerReferral, error) {
	const q = `SELECT referral_no, broker_ref, voyage_ref, treaty_ref, lien_flag, tax_amount
		FROM qnm.emea_broker_referral WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerReferralByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerReferral
	for rows.Next() {
		var r EmeaBrokerReferral
		if err := rows.Scan(&r.ReferralNo, &r.BrokerRef, &r.VoyageRef, &r.TreatyRef, &r.LienFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerReferralByPerilCode returns every emea broker referral matching the peril code.
func (s *Store) FindEmeaBrokerReferralByPerilCode(ctx context.Context, perilCode string) ([]EmeaBrokerReferral, error) {
	const q = `SELECT referral_no, broker_ref, voyage_ref, treaty_ref, lien_flag, tax_amount
		FROM qnm.emea_broker_referral WHERE peril_code = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerReferralByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerReferral
	for rows.Next() {
		var r EmeaBrokerReferral
		if err := rows.Scan(&r.ReferralNo, &r.BrokerRef, &r.VoyageRef, &r.TreatyRef, &r.LienFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerReferralWithinLimit5 reconciles emea broker referral for sanction screening.
func IsEmeaBrokerReferralWithinLimit5(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerReferralByPerilCode2 returns every emea broker referral matching the peril code.
func (s *Store) FindEmeaBrokerReferralByPerilCode2(ctx context.Context, perilCode string) ([]EmeaBrokerReferral, error) {
	const q = `SELECT referral_no, broker_ref, voyage_ref, treaty_ref, lien_flag, tax_amount
		FROM qnm.emea_broker_referral WHERE peril_code = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerReferralByPerilCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerReferral
	for rows.Next() {
		var r EmeaBrokerReferral
		if err := rows.Scan(&r.ReferralNo, &r.BrokerRef, &r.VoyageRef, &r.TreatyRef, &r.LienFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerReferralWithinAuthority4 reconciles emea broker referral for the claims handler queue.
func IsEmeaBrokerReferralWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerReferralWithinAuthority5 reports on emea broker referral for the claims handler queue.
func IsEmeaBrokerReferralWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

