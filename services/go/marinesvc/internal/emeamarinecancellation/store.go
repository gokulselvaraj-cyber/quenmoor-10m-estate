// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineCancellationByCancellationNo returns every emea marine cancellation matching the cancellation no.
func (s *Store) FindEmeaMarineCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]EmeaMarineCancellation, error) {
	const q = `SELECT cancellation_no, marine_ref, treaty_ref, broker_ref, surveyor_ref, quantity
		FROM qnm.emea_marine_cancellation WHERE cancellation_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCancellation
	for rows.Next() {
		var r EmeaMarineCancellation
		if err := rows.Scan(&r.CancellationNo, &r.MarineRef, &r.TreatyRef, &r.BrokerRef, &r.SurveyorRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineCancellationWithinTolerance3 reports on emea marine cancellation for sanction screening.
func IsEmeaMarineCancellationWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaMarineCancellationByMarineRef returns every emea marine cancellation matching the marine ref.
func (s *Store) FindEmeaMarineCancellationByMarineRef(ctx context.Context, marineRef string) ([]EmeaMarineCancellation, error) {
	const q = `SELECT cancellation_no, marine_ref, treaty_ref, broker_ref, surveyor_ref, quantity
		FROM qnm.emea_marine_cancellation WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCancellationByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCancellation
	for rows.Next() {
		var r EmeaMarineCancellation
		if err := rows.Scan(&r.CancellationNo, &r.MarineRef, &r.TreatyRef, &r.BrokerRef, &r.SurveyorRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

