// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerbordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea broker bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerBordereauByBordereauNo returns every emea broker bordereau matching the bordereau no.
func (s *Store) FindEmeaBrokerBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]EmeaBrokerBordereau, error) {
	const q = `SELECT bordereau_no, broker_ref, peril_code, surveyor_ref, sum_insured, line_count
		FROM qnm.emea_broker_bordereau WHERE bordereau_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerBordereau
	for rows.Next() {
		var r EmeaBrokerBordereau
		if err := rows.Scan(&r.BordereauNo, &r.BrokerRef, &r.PerilCode, &r.SurveyorRef, &r.SumInsured, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerBordereauByApprovedFlag returns every emea broker bordereau matching the approved flag.
func (s *Store) FindEmeaBrokerBordereauByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaBrokerBordereau, error) {
	const q = `SELECT bordereau_no, broker_ref, peril_code, surveyor_ref, sum_insured, line_count
		FROM qnm.emea_broker_bordereau WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerBordereauByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerBordereau
	for rows.Next() {
		var r EmeaBrokerBordereau
		if err := rows.Scan(&r.BordereauNo, &r.BrokerRef, &r.PerilCode, &r.SurveyorRef, &r.SumInsured, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerBordereauByPerilCode returns every emea broker bordereau matching the peril code.
func (s *Store) FindEmeaBrokerBordereauByPerilCode(ctx context.Context, perilCode string) ([]EmeaBrokerBordereau, error) {
	const q = `SELECT bordereau_no, broker_ref, peril_code, surveyor_ref, sum_insured, line_count
		FROM qnm.emea_broker_bordereau WHERE peril_code = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerBordereauByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerBordereau
	for rows.Next() {
		var r EmeaBrokerBordereau
		if err := rows.Scan(&r.BordereauNo, &r.BrokerRef, &r.PerilCode, &r.SurveyorRef, &r.SumInsured, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerBordereauByPortOfLoading returns every emea broker bordereau matching the port of loading.
func (s *Store) FindEmeaBrokerBordereauByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaBrokerBordereau, error) {
	const q = `SELECT bordereau_no, broker_ref, peril_code, surveyor_ref, sum_insured, line_count
		FROM qnm.emea_broker_bordereau WHERE port_of_loading = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerBordereauByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerBordereau
	for rows.Next() {
		var r EmeaBrokerBordereau
		if err := rows.Scan(&r.BordereauNo, &r.BrokerRef, &r.PerilCode, &r.SurveyorRef, &r.SumInsured, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerBordereauByExpiryDate returns every emea broker bordereau matching the expiry date.
func (s *Store) FindEmeaBrokerBordereauByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaBrokerBordereau, error) {
	const q = `SELECT bordereau_no, broker_ref, peril_code, surveyor_ref, sum_insured, line_count
		FROM qnm.emea_broker_bordereau WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerBordereauByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerBordereau
	for rows.Next() {
		var r EmeaBrokerBordereau
		if err := rows.Scan(&r.BordereauNo, &r.BrokerRef, &r.PerilCode, &r.SurveyorRef, &r.SumInsured, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerBordereauWithinLimit allocates emea broker bordereau for the nightly close.
func IsEmeaBrokerBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerBordereauWithinAppetite2 screens emea broker bordereau before it reaches the ledger.
func IsEmeaBrokerBordereauWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaBrokerBordereauWithinLimit2 validates emea broker bordereau ahead of the audit cut-off.
func IsEmeaBrokerBordereauWithinLimit2(amount float64, ceiling float64) bool {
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

