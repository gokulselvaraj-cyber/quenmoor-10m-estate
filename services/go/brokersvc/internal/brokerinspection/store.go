// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerInspectionByInspectionNo returns every broker inspection matching the inspection no.
func (s *Store) FindBrokerInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]BrokerInspection, error) {
	const q = `SELECT inspection_no, broker_ref, insured_name, quantity, cancelled_flag, created_ts
		FROM qnm.broker_inspection WHERE inspection_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerInspection
	for rows.Next() {
		var r BrokerInspection
		if err := rows.Scan(&r.InspectionNo, &r.BrokerRef, &r.InsuredName, &r.Quantity, &r.CancelledFlag, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerInspectionByInspectionNo2 returns every broker inspection matching the inspection no.
func (s *Store) FindBrokerInspectionByInspectionNo2(ctx context.Context, inspectionNo string) ([]BrokerInspection, error) {
	const q = `SELECT inspection_no, broker_ref, insured_name, quantity, cancelled_flag, created_ts
		FROM qnm.broker_inspection WHERE inspection_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInspectionByInspectionNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerInspection
	for rows.Next() {
		var r BrokerInspection
		if err := rows.Scan(&r.InspectionNo, &r.BrokerRef, &r.InsuredName, &r.Quantity, &r.CancelledFlag, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerInspectionByBrokerRef returns every broker inspection matching the broker ref.
func (s *Store) FindBrokerInspectionByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerInspection, error) {
	const q = `SELECT inspection_no, broker_ref, insured_name, quantity, cancelled_flag, created_ts
		FROM qnm.broker_inspection WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInspectionByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerInspection
	for rows.Next() {
		var r BrokerInspection
		if err := rows.Scan(&r.InspectionNo, &r.BrokerRef, &r.InsuredName, &r.Quantity, &r.CancelledFlag, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerInspectionWithinAppetite2 screens broker inspection so finance can reconcile.
func IsBrokerInspectionWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsBrokerInspectionWithinTolerance2 re-rates broker inspection when the vessel changes flag.
func IsBrokerInspectionWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsBrokerInspectionWithinLimit4 posts broker inspection for the monthly bordereau.
func IsBrokerInspectionWithinLimit4(amount float64, ceiling float64) bool {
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

// FindBrokerInspectionByInspectionNo3 returns every broker inspection matching the inspection no.
func (s *Store) FindBrokerInspectionByInspectionNo3(ctx context.Context, inspectionNo string) ([]BrokerInspection, error) {
	const q = `SELECT inspection_no, broker_ref, insured_name, quantity, cancelled_flag, created_ts
		FROM qnm.broker_inspection WHERE inspection_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInspectionByInspectionNo3: %w", err)
	}
	defer rows.Close()
	var out []BrokerInspection
	for rows.Next() {
		var r BrokerInspection
		if err := rows.Scan(&r.InspectionNo, &r.BrokerRef, &r.InsuredName, &r.Quantity, &r.CancelledFlag, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerInspectionWithinTolerance3 re-rates broker inspection for the nightly close.
func IsBrokerInspectionWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

