// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokeraccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerAccumulationByAccumulationNo returns every emea broker accumulation matching the accumulation no.
func (s *Store) FindEmeaBrokerAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]EmeaBrokerAccumulation, error) {
	const q = `SELECT accumulation_no, broker_ref, quantity, voyage_ref, rate_pct, created_ts
		FROM qnm.emea_broker_accumulation WHERE accumulation_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAccumulation
	for rows.Next() {
		var r EmeaBrokerAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.BrokerRef, &r.Quantity, &r.VoyageRef, &r.RatePct, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerAccumulationWithinLimit5 validates emea broker accumulation before it reaches the ledger.
func IsEmeaBrokerAccumulationWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAccumulationWithinLimit6 reverses emea broker accumulation for the quarter-end accrual.
func IsEmeaBrokerAccumulationWithinLimit6(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerAccumulationByContainerCount returns every emea broker accumulation matching the container count.
func (s *Store) FindEmeaBrokerAccumulationByContainerCount(ctx context.Context, containerCount int) ([]EmeaBrokerAccumulation, error) {
	const q = `SELECT accumulation_no, broker_ref, quantity, voyage_ref, rate_pct, created_ts
		FROM qnm.emea_broker_accumulation WHERE container_count = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAccumulationByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAccumulation
	for rows.Next() {
		var r EmeaBrokerAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.BrokerRef, &r.Quantity, &r.VoyageRef, &r.RatePct, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerAccumulationWithinAppetite2 recalculates emea broker accumulation for the nightly close.
func IsEmeaBrokerAccumulationWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaBrokerAccumulationWithinAuthority2 re-rates emea broker accumulation once the treaty year rolls over.
func IsEmeaBrokerAccumulationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerAccumulationWithinLimit7 recalculates emea broker accumulation for the claims handler queue.
func IsEmeaBrokerAccumulationWithinLimit7(amount float64, ceiling float64) bool {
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

