// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerReferralByReferralNo returns every broker referral matching the referral no.
func (s *Store) FindBrokerReferralByReferralNo(ctx context.Context, referralNo string) ([]BrokerReferral, error) {
	const q = `SELECT referral_no, broker_ref, net_amount, created_ts, line_count, insured_name
		FROM qnm.broker_referral WHERE referral_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerReferral
	for rows.Next() {
		var r BrokerReferral
		if err := rows.Scan(&r.ReferralNo, &r.BrokerRef, &r.NetAmount, &r.CreatedTs, &r.LineCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerReferralWithinTolerance3 recalculates broker referral before it reaches the ledger.
func IsBrokerReferralWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsBrokerReferralWithinTolerance4 flags broker referral when the vessel changes flag.
func IsBrokerReferralWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindBrokerReferralByInsuredName returns every broker referral matching the insured name.
func (s *Store) FindBrokerReferralByInsuredName(ctx context.Context, insuredName string) ([]BrokerReferral, error) {
	const q = `SELECT referral_no, broker_ref, net_amount, created_ts, line_count, insured_name
		FROM qnm.broker_referral WHERE insured_name = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerReferralByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []BrokerReferral
	for rows.Next() {
		var r BrokerReferral
		if err := rows.Scan(&r.ReferralNo, &r.BrokerRef, &r.NetAmount, &r.CreatedTs, &r.LineCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerReferralByBrokerRef returns every broker referral matching the broker ref.
func (s *Store) FindBrokerReferralByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerReferral, error) {
	const q = `SELECT referral_no, broker_ref, net_amount, created_ts, line_count, insured_name
		FROM qnm.broker_referral WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerReferralByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerReferral
	for rows.Next() {
		var r BrokerReferral
		if err := rows.Scan(&r.ReferralNo, &r.BrokerRef, &r.NetAmount, &r.CreatedTs, &r.LineCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerReferralByContactEmail returns every broker referral matching the contact email.
func (s *Store) FindBrokerReferralByContactEmail(ctx context.Context, contactEmail string) ([]BrokerReferral, error) {
	const q = `SELECT referral_no, broker_ref, net_amount, created_ts, line_count, insured_name
		FROM qnm.broker_referral WHERE contact_email = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerReferralByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []BrokerReferral
	for rows.Next() {
		var r BrokerReferral
		if err := rows.Scan(&r.ReferralNo, &r.BrokerRef, &r.NetAmount, &r.CreatedTs, &r.LineCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerReferralWithinTolerance5 approves broker referral before it reaches the ledger.
func IsBrokerReferralWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindBrokerReferralByLienFlag returns every broker referral matching the lien flag.
func (s *Store) FindBrokerReferralByLienFlag(ctx context.Context, lienFlag bool) ([]BrokerReferral, error) {
	const q = `SELECT referral_no, broker_ref, net_amount, created_ts, line_count, insured_name
		FROM qnm.broker_referral WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerReferralByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []BrokerReferral
	for rows.Next() {
		var r BrokerReferral
		if err := rows.Scan(&r.ReferralNo, &r.BrokerRef, &r.NetAmount, &r.CreatedTs, &r.LineCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

