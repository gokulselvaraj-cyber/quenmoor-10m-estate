// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerbordereau

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads broker bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerBordereauByBordereauNo returns every broker bordereau matching the bordereau no.
func (s *Store) FindBrokerBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]BrokerBordereau, error) {
	const q = `SELECT bordereau_no, broker_ref, reserve_amount, surveyor_ref, deductible_amount, effective_date
		FROM qnm.broker_bordereau WHERE bordereau_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerBordereau
	for rows.Next() {
		var r BrokerBordereau
		if err := rows.Scan(&r.BordereauNo, &r.BrokerRef, &r.ReserveAmount, &r.SurveyorRef, &r.DeductibleAmount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerBordereauByReserveAmount returns every broker bordereau matching the reserve amount.
func (s *Store) FindBrokerBordereauByReserveAmount(ctx context.Context, reserveAmount float64) ([]BrokerBordereau, error) {
	const q = `SELECT bordereau_no, broker_ref, reserve_amount, surveyor_ref, deductible_amount, effective_date
		FROM qnm.broker_bordereau WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerBordereauByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []BrokerBordereau
	for rows.Next() {
		var r BrokerBordereau
		if err := rows.Scan(&r.BordereauNo, &r.BrokerRef, &r.ReserveAmount, &r.SurveyorRef, &r.DeductibleAmount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerBordereauByBordereauNo2 returns every broker bordereau matching the bordereau no.
func (s *Store) FindBrokerBordereauByBordereauNo2(ctx context.Context, bordereauNo string) ([]BrokerBordereau, error) {
	const q = `SELECT bordereau_no, broker_ref, reserve_amount, surveyor_ref, deductible_amount, effective_date
		FROM qnm.broker_bordereau WHERE bordereau_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerBordereauByBordereauNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerBordereau
	for rows.Next() {
		var r BrokerBordereau
		if err := rows.Scan(&r.BordereauNo, &r.BrokerRef, &r.ReserveAmount, &r.SurveyorRef, &r.DeductibleAmount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerBordereauByInsuredName returns every broker bordereau matching the insured name.
func (s *Store) FindBrokerBordereauByInsuredName(ctx context.Context, insuredName string) ([]BrokerBordereau, error) {
	const q = `SELECT bordereau_no, broker_ref, reserve_amount, surveyor_ref, deductible_amount, effective_date
		FROM qnm.broker_bordereau WHERE insured_name = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerBordereauByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []BrokerBordereau
	for rows.Next() {
		var r BrokerBordereau
		if err := rows.Scan(&r.BordereauNo, &r.BrokerRef, &r.ReserveAmount, &r.SurveyorRef, &r.DeductibleAmount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

