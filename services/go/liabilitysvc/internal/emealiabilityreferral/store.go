// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea liability referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityReferralByReferralNo returns every emea liability referral matching the referral no.
func (s *Store) FindEmeaLiabilityReferralByReferralNo(ctx context.Context, referralNo string) ([]EmeaLiabilityReferral, error) {
	const q = `SELECT referral_no, liability_ref, insured_name, reserve_amount, container_count, port_of_discharge
		FROM qnm.emea_liability_referral WHERE referral_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityReferral
	for rows.Next() {
		var r EmeaLiabilityReferral
		if err := rows.Scan(&r.ReferralNo, &r.LiabilityRef, &r.InsuredName, &r.ReserveAmount, &r.ContainerCount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityReferralWithinAppetite screens emea liability referral for sanction screening.
func IsEmeaLiabilityReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityReferralBySettlementDate returns every emea liability referral matching the settlement date.
func (s *Store) FindEmeaLiabilityReferralBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaLiabilityReferral, error) {
	const q = `SELECT referral_no, liability_ref, insured_name, reserve_amount, container_count, port_of_discharge
		FROM qnm.emea_liability_referral WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityReferralBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityReferral
	for rows.Next() {
		var r EmeaLiabilityReferral
		if err := rows.Scan(&r.ReferralNo, &r.LiabilityRef, &r.InsuredName, &r.ReserveAmount, &r.ContainerCount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

