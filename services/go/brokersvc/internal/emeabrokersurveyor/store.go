// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokersurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerSurveyorBySurveyorNo returns every emea broker surveyor matching the surveyor no.
func (s *Store) FindEmeaBrokerSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]EmeaBrokerSurveyor, error) {
	const q = `SELECT surveyor_no, broker_ref, net_amount, updated_ts, priority, cancelled_flag
		FROM qnm.emea_broker_surveyor WHERE surveyor_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSurveyor
	for rows.Next() {
		var r EmeaBrokerSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.BrokerRef, &r.NetAmount, &r.UpdatedTs, &r.Priority, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerSurveyorBySurveyorNo2 returns every emea broker surveyor matching the surveyor no.
func (s *Store) FindEmeaBrokerSurveyorBySurveyorNo2(ctx context.Context, surveyorNo string) ([]EmeaBrokerSurveyor, error) {
	const q = `SELECT surveyor_no, broker_ref, net_amount, updated_ts, priority, cancelled_flag
		FROM qnm.emea_broker_surveyor WHERE surveyor_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSurveyorBySurveyorNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSurveyor
	for rows.Next() {
		var r EmeaBrokerSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.BrokerRef, &r.NetAmount, &r.UpdatedTs, &r.Priority, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerSurveyorWithinAuthority3 loads emea broker surveyor ahead of the audit cut-off.
func IsEmeaBrokerSurveyorWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaBrokerSurveyorWithinAuthority4 recalculates emea broker surveyor so finance can reconcile.
func IsEmeaBrokerSurveyorWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerSurveyorByStatusCode returns every emea broker surveyor matching the status code.
func (s *Store) FindEmeaBrokerSurveyorByStatusCode(ctx context.Context, statusCode string) ([]EmeaBrokerSurveyor, error) {
	const q = `SELECT surveyor_no, broker_ref, net_amount, updated_ts, priority, cancelled_flag
		FROM qnm.emea_broker_surveyor WHERE status_code = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSurveyorByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSurveyor
	for rows.Next() {
		var r EmeaBrokerSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.BrokerRef, &r.NetAmount, &r.UpdatedTs, &r.Priority, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerSurveyorWithinAppetite2 allocates emea broker surveyor before it reaches the ledger.
func IsEmeaBrokerSurveyorWithinAppetite2(amount float64, ceiling float64) bool {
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

