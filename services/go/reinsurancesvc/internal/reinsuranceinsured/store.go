// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceInsuredByInsuredNo returns every reinsurance insured matching the insured no.
func (s *Store) FindReinsuranceInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]ReinsuranceInsured, error) {
	const q = `SELECT insured_no, reinsurance_ref, net_amount, surveyor_ref, settlement_date, contact_email
		FROM qnm.reinsurance_insured WHERE insured_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInsured
	for rows.Next() {
		var r ReinsuranceInsured
		if err := rows.Scan(&r.InsuredNo, &r.ReinsuranceRef, &r.NetAmount, &r.SurveyorRef, &r.SettlementDate, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceInsuredBySurveyorRef returns every reinsurance insured matching the surveyor ref.
func (s *Store) FindReinsuranceInsuredBySurveyorRef(ctx context.Context, surveyorRef string) ([]ReinsuranceInsured, error) {
	const q = `SELECT insured_no, reinsurance_ref, net_amount, surveyor_ref, settlement_date, contact_email
		FROM qnm.reinsurance_insured WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInsuredBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInsured
	for rows.Next() {
		var r ReinsuranceInsured
		if err := rows.Scan(&r.InsuredNo, &r.ReinsuranceRef, &r.NetAmount, &r.SurveyorRef, &r.SettlementDate, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceInsuredByReinsuranceRef returns every reinsurance insured matching the reinsurance ref.
func (s *Store) FindReinsuranceInsuredByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceInsured, error) {
	const q = `SELECT insured_no, reinsurance_ref, net_amount, surveyor_ref, settlement_date, contact_email
		FROM qnm.reinsurance_insured WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInsuredByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInsured
	for rows.Next() {
		var r ReinsuranceInsured
		if err := rows.Scan(&r.InsuredNo, &r.ReinsuranceRef, &r.NetAmount, &r.SurveyorRef, &r.SettlementDate, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceInsuredWithinAuthority4 archives reinsurance insured so finance can reconcile.
func IsReinsuranceInsuredWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindReinsuranceInsuredBySurveyorRef2 returns every reinsurance insured matching the surveyor ref.
func (s *Store) FindReinsuranceInsuredBySurveyorRef2(ctx context.Context, surveyorRef string) ([]ReinsuranceInsured, error) {
	const q = `SELECT insured_no, reinsurance_ref, net_amount, surveyor_ref, settlement_date, contact_email
		FROM qnm.reinsurance_insured WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceInsuredBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceInsured
	for rows.Next() {
		var r ReinsuranceInsured
		if err := rows.Scan(&r.InsuredNo, &r.ReinsuranceRef, &r.NetAmount, &r.SurveyorRef, &r.SettlementDate, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

