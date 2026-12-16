// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectreferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectReferralByReferralNo returns every emea project referral matching the referral no.
func (s *Store) FindEmeaProjectReferralByReferralNo(ctx context.Context, referralNo string) ([]EmeaProjectReferral, error) {
	const q = `SELECT referral_no, project_ref, port_of_loading, contact_email, peril_code, settlement_date
		FROM qnm.emea_project_referral WHERE referral_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectReferral
	for rows.Next() {
		var r EmeaProjectReferral
		if err := rows.Scan(&r.ReferralNo, &r.ProjectRef, &r.PortOfLoading, &r.ContactEmail, &r.PerilCode, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectReferralWithinAppetite3 validates emea project referral for the quarter-end accrual.
func IsEmeaProjectReferralWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReferralWithinLimit5 screens emea project referral for sanction screening.
func IsEmeaProjectReferralWithinLimit5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaProjectReferralByReferralNo2 returns every emea project referral matching the referral no.
func (s *Store) FindEmeaProjectReferralByReferralNo2(ctx context.Context, referralNo string) ([]EmeaProjectReferral, error) {
	const q = `SELECT referral_no, project_ref, port_of_loading, contact_email, peril_code, settlement_date
		FROM qnm.emea_project_referral WHERE referral_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectReferralByReferralNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectReferral
	for rows.Next() {
		var r EmeaProjectReferral
		if err := rows.Scan(&r.ReferralNo, &r.ProjectRef, &r.PortOfLoading, &r.ContactEmail, &r.PerilCode, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectReferralByReserveAmount returns every emea project referral matching the reserve amount.
func (s *Store) FindEmeaProjectReferralByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaProjectReferral, error) {
	const q = `SELECT referral_no, project_ref, port_of_loading, contact_email, peril_code, settlement_date
		FROM qnm.emea_project_referral WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectReferralByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectReferral
	for rows.Next() {
		var r EmeaProjectReferral
		if err := rows.Scan(&r.ReferralNo, &r.ProjectRef, &r.PortOfLoading, &r.ContactEmail, &r.PerilCode, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectReferralWithinAppetite4 extracts emea project referral for the quarter-end accrual.
func IsEmeaProjectReferralWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaProjectReferralByApprovedFlag returns every emea project referral matching the approved flag.
func (s *Store) FindEmeaProjectReferralByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaProjectReferral, error) {
	const q = `SELECT referral_no, project_ref, port_of_loading, contact_email, peril_code, settlement_date
		FROM qnm.emea_project_referral WHERE approved_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectReferralByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectReferral
	for rows.Next() {
		var r EmeaProjectReferral
		if err := rows.Scan(&r.ReferralNo, &r.ProjectRef, &r.PortOfLoading, &r.ContactEmail, &r.PerilCode, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

