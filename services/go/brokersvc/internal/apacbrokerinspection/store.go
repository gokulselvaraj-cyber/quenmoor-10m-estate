// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac broker inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerInspectionByInspectionNo returns every apac broker inspection matching the inspection no.
func (s *Store) FindApacBrokerInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]ApacBrokerInspection, error) {
	const q = `SELECT inspection_no, broker_ref, cancelled_flag, created_ts, status_code, priority
		FROM qnm.apac_broker_inspection WHERE inspection_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerInspection
	for rows.Next() {
		var r ApacBrokerInspection
		if err := rows.Scan(&r.InspectionNo, &r.BrokerRef, &r.CancelledFlag, &r.CreatedTs, &r.StatusCode, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerInspectionByVoyageRef returns every apac broker inspection matching the voyage ref.
func (s *Store) FindApacBrokerInspectionByVoyageRef(ctx context.Context, voyageRef string) ([]ApacBrokerInspection, error) {
	const q = `SELECT inspection_no, broker_ref, cancelled_flag, created_ts, status_code, priority
		FROM qnm.apac_broker_inspection WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerInspectionByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerInspection
	for rows.Next() {
		var r ApacBrokerInspection
		if err := rows.Scan(&r.InspectionNo, &r.BrokerRef, &r.CancelledFlag, &r.CreatedTs, &r.StatusCode, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerInspectionWithinTolerance4 reverses apac broker inspection for the claims handler queue.
func IsApacBrokerInspectionWithinTolerance4(amount float64, ceiling float64) bool {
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

