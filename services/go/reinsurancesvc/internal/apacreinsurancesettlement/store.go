// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancesettlement

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac reinsurance settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacReinsuranceSettlementBySettlementNo returns every apac reinsurance settlement matching the settlement no.
func (s *Store) FindApacReinsuranceSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]ApacReinsuranceSettlement, error) {
	const q = `SELECT settlement_no, reinsurance_ref, expiry_date, insured_name, rate_pct, cancelled_flag
		FROM qnm.apac_reinsurance_settlement WHERE settlement_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceSettlement
	for rows.Next() {
		var r ApacReinsuranceSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.InsuredName, &r.RatePct, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceSettlementByDeductibleAmount returns every apac reinsurance settlement matching the deductible amount.
func (s *Store) FindApacReinsuranceSettlementByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ApacReinsuranceSettlement, error) {
	const q = `SELECT settlement_no, reinsurance_ref, expiry_date, insured_name, rate_pct, cancelled_flag
		FROM qnm.apac_reinsurance_settlement WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceSettlementByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceSettlement
	for rows.Next() {
		var r ApacReinsuranceSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.InsuredName, &r.RatePct, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceSettlementByRatePct returns every apac reinsurance settlement matching the rate pct.
func (s *Store) FindApacReinsuranceSettlementByRatePct(ctx context.Context, ratePct float64) ([]ApacReinsuranceSettlement, error) {
	const q = `SELECT settlement_no, reinsurance_ref, expiry_date, insured_name, rate_pct, cancelled_flag
		FROM qnm.apac_reinsurance_settlement WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceSettlementByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceSettlement
	for rows.Next() {
		var r ApacReinsuranceSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.InsuredName, &r.RatePct, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

