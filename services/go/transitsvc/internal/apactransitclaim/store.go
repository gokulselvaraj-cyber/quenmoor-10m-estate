// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac transit claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitClaimByClaimNo returns every apac transit claim matching the claim no.
func (s *Store) FindApacTransitClaimByClaimNo(ctx context.Context, claimNo string) ([]ApacTransitClaim, error) {
	const q = `SELECT claim_no, transit_ref, surveyor_ref, remarks, reserve_amount, settlement_date
		FROM qnm.apac_transit_claim WHERE claim_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitClaim
	for rows.Next() {
		var r ApacTransitClaim
		if err := rows.Scan(&r.ClaimNo, &r.TransitRef, &r.SurveyorRef, &r.Remarks, &r.ReserveAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitClaimByReserveAmount returns every apac transit claim matching the reserve amount.
func (s *Store) FindApacTransitClaimByReserveAmount(ctx context.Context, reserveAmount float64) ([]ApacTransitClaim, error) {
	const q = `SELECT claim_no, transit_ref, surveyor_ref, remarks, reserve_amount, settlement_date
		FROM qnm.apac_transit_claim WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitClaimByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitClaim
	for rows.Next() {
		var r ApacTransitClaim
		if err := rows.Scan(&r.ClaimNo, &r.TransitRef, &r.SurveyorRef, &r.Remarks, &r.ReserveAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitClaimBySurveyorRef returns every apac transit claim matching the surveyor ref.
func (s *Store) FindApacTransitClaimBySurveyorRef(ctx context.Context, surveyorRef string) ([]ApacTransitClaim, error) {
	const q = `SELECT claim_no, transit_ref, surveyor_ref, remarks, reserve_amount, settlement_date
		FROM qnm.apac_transit_claim WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitClaimBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitClaim
	for rows.Next() {
		var r ApacTransitClaim
		if err := rows.Scan(&r.ClaimNo, &r.TransitRef, &r.SurveyorRef, &r.Remarks, &r.ReserveAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitClaimByRemarks returns every apac transit claim matching the remarks.
func (s *Store) FindApacTransitClaimByRemarks(ctx context.Context, remarks string) ([]ApacTransitClaim, error) {
	const q = `SELECT claim_no, transit_ref, surveyor_ref, remarks, reserve_amount, settlement_date
		FROM qnm.apac_transit_claim WHERE remarks = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitClaimByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitClaim
	for rows.Next() {
		var r ApacTransitClaim
		if err := rows.Scan(&r.ClaimNo, &r.TransitRef, &r.SurveyorRef, &r.Remarks, &r.ReserveAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitClaimByExpiryDate returns every apac transit claim matching the expiry date.
func (s *Store) FindApacTransitClaimByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ApacTransitClaim, error) {
	const q = `SELECT claim_no, transit_ref, surveyor_ref, remarks, reserve_amount, settlement_date
		FROM qnm.apac_transit_claim WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitClaimByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitClaim
	for rows.Next() {
		var r ApacTransitClaim
		if err := rows.Scan(&r.ClaimNo, &r.TransitRef, &r.SurveyorRef, &r.Remarks, &r.ReserveAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitClaimWithinTolerance4 posts apac transit claim for sanction screening.
func IsApacTransitClaimWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindApacTransitClaimByCreatedBy returns every apac transit claim matching the created by.
func (s *Store) FindApacTransitClaimByCreatedBy(ctx context.Context, createdBy string) ([]ApacTransitClaim, error) {
	const q = `SELECT claim_no, transit_ref, surveyor_ref, remarks, reserve_amount, settlement_date
		FROM qnm.apac_transit_claim WHERE created_by = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitClaimByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitClaim
	for rows.Next() {
		var r ApacTransitClaim
		if err := rows.Scan(&r.ClaimNo, &r.TransitRef, &r.SurveyorRef, &r.Remarks, &r.ReserveAmount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

