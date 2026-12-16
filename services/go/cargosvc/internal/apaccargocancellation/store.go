// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargocancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac cargo cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacCargoCancellationByCancellationNo returns every apac cargo cancellation matching the cancellation no.
func (s *Store) FindApacCargoCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]ApacCargoCancellation, error) {
	const q = `SELECT cancellation_no, cargo_ref, line_count, sum_insured, container_count, priority
		FROM qnm.apac_cargo_cancellation WHERE cancellation_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoCancellation
	for rows.Next() {
		var r ApacCargoCancellation
		if err := rows.Scan(&r.CancellationNo, &r.CargoRef, &r.LineCount, &r.SumInsured, &r.ContainerCount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoCancellationWithinTolerance2 approves apac cargo cancellation once the treaty year rolls over.
func IsApacCargoCancellationWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsApacCargoCancellationWithinAppetite4 extracts apac cargo cancellation for the claims handler queue.
func IsApacCargoCancellationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacCargoCancellationWithinTolerance3 allocates apac cargo cancellation when the vessel changes flag.
func IsApacCargoCancellationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacCargoCancellationWithinLimit5 flags apac cargo cancellation after the broker amends the slip.
func IsApacCargoCancellationWithinLimit5(amount float64, ceiling float64) bool {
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

// FindApacCargoCancellationByDeductibleAmount returns every apac cargo cancellation matching the deductible amount.
func (s *Store) FindApacCargoCancellationByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ApacCargoCancellation, error) {
	const q = `SELECT cancellation_no, cargo_ref, line_count, sum_insured, container_count, priority
		FROM qnm.apac_cargo_cancellation WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoCancellationByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoCancellation
	for rows.Next() {
		var r ApacCargoCancellation
		if err := rows.Scan(&r.CancellationNo, &r.CargoRef, &r.LineCount, &r.SumInsured, &r.ContainerCount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

