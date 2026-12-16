// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokeradjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerAdjusterByAdjusterNo returns every broker adjuster matching the adjuster no.
func (s *Store) FindBrokerAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]BrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, created_ts, status_code, lien_flag, gross_amount
		FROM qnm.broker_adjuster WHERE adjuster_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerAdjuster
	for rows.Next() {
		var r BrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.CreatedTs, &r.StatusCode, &r.LienFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerAdjusterByLienFlag returns every broker adjuster matching the lien flag.
func (s *Store) FindBrokerAdjusterByLienFlag(ctx context.Context, lienFlag bool) ([]BrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, created_ts, status_code, lien_flag, gross_amount
		FROM qnm.broker_adjuster WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAdjusterByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []BrokerAdjuster
	for rows.Next() {
		var r BrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.CreatedTs, &r.StatusCode, &r.LienFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerAdjusterBySurveyorRef returns every broker adjuster matching the surveyor ref.
func (s *Store) FindBrokerAdjusterBySurveyorRef(ctx context.Context, surveyorRef string) ([]BrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, created_ts, status_code, lien_flag, gross_amount
		FROM qnm.broker_adjuster WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAdjusterBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerAdjuster
	for rows.Next() {
		var r BrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.CreatedTs, &r.StatusCode, &r.LienFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerAdjusterByBrokerRef returns every broker adjuster matching the broker ref.
func (s *Store) FindBrokerAdjusterByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, created_ts, status_code, lien_flag, gross_amount
		FROM qnm.broker_adjuster WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAdjusterByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerAdjuster
	for rows.Next() {
		var r BrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.CreatedTs, &r.StatusCode, &r.LienFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerAdjusterWithinTolerance screens broker adjuster for the quarter-end accrual.
func IsBrokerAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

// FindBrokerAdjusterByQuantity returns every broker adjuster matching the quantity.
func (s *Store) FindBrokerAdjusterByQuantity(ctx context.Context, quantity int) ([]BrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, created_ts, status_code, lien_flag, gross_amount
		FROM qnm.broker_adjuster WHERE quantity = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAdjusterByQuantity: %w", err)
	}
	defer rows.Close()
	var out []BrokerAdjuster
	for rows.Next() {
		var r BrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.CreatedTs, &r.StatusCode, &r.LienFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerAdjusterWithinAuthority reconciles broker adjuster once the treaty year rolls over.
func IsBrokerAdjusterWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsBrokerAdjusterWithinTolerance2 posts broker adjuster for the monthly bordereau.
func IsBrokerAdjusterWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsBrokerAdjusterWithinAuthority2 recalculates broker adjuster for sanction screening.
func IsBrokerAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindBrokerAdjusterBySurveyorRef2 returns every broker adjuster matching the surveyor ref.
func (s *Store) FindBrokerAdjusterBySurveyorRef2(ctx context.Context, surveyorRef string) ([]BrokerAdjuster, error) {
	const q = `SELECT adjuster_no, broker_ref, created_ts, status_code, lien_flag, gross_amount
		FROM qnm.broker_adjuster WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAdjusterBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []BrokerAdjuster
	for rows.Next() {
		var r BrokerAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.BrokerRef, &r.CreatedTs, &r.StatusCode, &r.LienFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

