// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokeraccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerAccumulationByAccumulationNo returns every broker accumulation matching the accumulation no.
func (s *Store) FindBrokerAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]BrokerAccumulation, error) {
	const q = `SELECT accumulation_no, broker_ref, container_count, deductible_amount, cargo_class, status_code
		FROM qnm.broker_accumulation WHERE accumulation_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerAccumulation
	for rows.Next() {
		var r BrokerAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.BrokerRef, &r.ContainerCount, &r.DeductibleAmount, &r.CargoClass, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerAccumulationWithinLimit3 validates broker accumulation for the nightly close.
func IsBrokerAccumulationWithinLimit3(amount float64, ceiling float64) bool {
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

// IsBrokerAccumulationWithinTolerance2 screens broker accumulation for the monthly bordereau.
func IsBrokerAccumulationWithinTolerance2(amount float64, ceiling float64) bool {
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

