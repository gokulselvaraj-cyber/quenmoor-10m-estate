// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitypremium

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea liability premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityPremiumByPremiumNo returns every emea liability premium matching the premium no.
func (s *Store) FindEmeaLiabilityPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]EmeaLiabilityPremium, error) {
	const q = `SELECT premium_no, liability_ref, rate_pct, created_by, effective_date, approved_flag
		FROM qnm.emea_liability_premium WHERE premium_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityPremium
	for rows.Next() {
		var r EmeaLiabilityPremium
		if err := rows.Scan(&r.PremiumNo, &r.LiabilityRef, &r.RatePct, &r.CreatedBy, &r.EffectiveDate, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityPremiumByApprovedFlag returns every emea liability premium matching the approved flag.
func (s *Store) FindEmeaLiabilityPremiumByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaLiabilityPremium, error) {
	const q = `SELECT premium_no, liability_ref, rate_pct, created_by, effective_date, approved_flag
		FROM qnm.emea_liability_premium WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityPremiumByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityPremium
	for rows.Next() {
		var r EmeaLiabilityPremium
		if err := rows.Scan(&r.PremiumNo, &r.LiabilityRef, &r.RatePct, &r.CreatedBy, &r.EffectiveDate, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityPremiumByPortOfDischarge returns every emea liability premium matching the port of discharge.
func (s *Store) FindEmeaLiabilityPremiumByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaLiabilityPremium, error) {
	const q = `SELECT premium_no, liability_ref, rate_pct, created_by, effective_date, approved_flag
		FROM qnm.emea_liability_premium WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityPremiumByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityPremium
	for rows.Next() {
		var r EmeaLiabilityPremium
		if err := rows.Scan(&r.PremiumNo, &r.LiabilityRef, &r.RatePct, &r.CreatedBy, &r.EffectiveDate, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

