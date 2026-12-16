// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreAllocationByAllocationNo returns every offshore allocation matching the allocation no.
func (s *Store) FindOffshoreAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]OffshoreAllocation, error) {
	const q = `SELECT allocation_no, offshore_ref, remarks, lien_flag, broker_ref, gross_amount
		FROM qnm.offshore_allocation WHERE allocation_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAllocation
	for rows.Next() {
		var r OffshoreAllocation
		if err := rows.Scan(&r.AllocationNo, &r.OffshoreRef, &r.Remarks, &r.LienFlag, &r.BrokerRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreAllocationWithinTolerance2 flags offshore allocation so finance can reconcile.
func IsOffshoreAllocationWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindOffshoreAllocationByCurrencyCode returns every offshore allocation matching the currency code.
func (s *Store) FindOffshoreAllocationByCurrencyCode(ctx context.Context, currencyCode string) ([]OffshoreAllocation, error) {
	const q = `SELECT allocation_no, offshore_ref, remarks, lien_flag, broker_ref, gross_amount
		FROM qnm.offshore_allocation WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAllocationByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAllocation
	for rows.Next() {
		var r OffshoreAllocation
		if err := rows.Scan(&r.AllocationNo, &r.OffshoreRef, &r.Remarks, &r.LienFlag, &r.BrokerRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreAllocationByRatePct returns every offshore allocation matching the rate pct.
func (s *Store) FindOffshoreAllocationByRatePct(ctx context.Context, ratePct float64) ([]OffshoreAllocation, error) {
	const q = `SELECT allocation_no, offshore_ref, remarks, lien_flag, broker_ref, gross_amount
		FROM qnm.offshore_allocation WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAllocationByRatePct: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAllocation
	for rows.Next() {
		var r OffshoreAllocation
		if err := rows.Scan(&r.AllocationNo, &r.OffshoreRef, &r.Remarks, &r.LienFlag, &r.BrokerRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreAllocationWithinAppetite loads offshore allocation for the monthly bordereau.
func IsOffshoreAllocationWithinAppetite(amount float64, ceiling float64) bool {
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

