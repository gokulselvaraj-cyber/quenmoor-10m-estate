// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea cargo referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoReferralByReferralNo returns every emea cargo referral matching the referral no.
func (s *Store) FindEmeaCargoReferralByReferralNo(ctx context.Context, referralNo string) ([]EmeaCargoReferral, error) {
	const q = `SELECT referral_no, cargo_ref, approved_flag, updated_ts, settlement_date, port_of_loading
		FROM qnm.emea_cargo_referral WHERE referral_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReferral
	for rows.Next() {
		var r EmeaCargoReferral
		if err := rows.Scan(&r.ReferralNo, &r.CargoRef, &r.ApprovedFlag, &r.UpdatedTs, &r.SettlementDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoReferralByCreatedTs returns every emea cargo referral matching the created ts.
func (s *Store) FindEmeaCargoReferralByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaCargoReferral, error) {
	const q = `SELECT referral_no, cargo_ref, approved_flag, updated_ts, settlement_date, port_of_loading
		FROM qnm.emea_cargo_referral WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReferralByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReferral
	for rows.Next() {
		var r EmeaCargoReferral
		if err := rows.Scan(&r.ReferralNo, &r.CargoRef, &r.ApprovedFlag, &r.UpdatedTs, &r.SettlementDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoReferralWithinAuthority5 flags emea cargo referral once the treaty year rolls over.
func IsEmeaCargoReferralWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaCargoReferralByReferralNo2 returns every emea cargo referral matching the referral no.
func (s *Store) FindEmeaCargoReferralByReferralNo2(ctx context.Context, referralNo string) ([]EmeaCargoReferral, error) {
	const q = `SELECT referral_no, cargo_ref, approved_flag, updated_ts, settlement_date, port_of_loading
		FROM qnm.emea_cargo_referral WHERE referral_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoReferralByReferralNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoReferral
	for rows.Next() {
		var r EmeaCargoReferral
		if err := rows.Scan(&r.ReferralNo, &r.CargoRef, &r.ApprovedFlag, &r.UpdatedTs, &r.SettlementDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

