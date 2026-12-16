// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerAllocationByAllocationNo returns every broker allocation matching the allocation no.
func (s *Store) FindBrokerAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]BrokerAllocation, error) {
	const q = `SELECT allocation_no, broker_ref, gross_weight_kg, surveyor_ref, net_amount, created_ts
		FROM qnm.broker_allocation WHERE allocation_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerAllocation
	for rows.Next() {
		var r BrokerAllocation
		if err := rows.Scan(&r.AllocationNo, &r.BrokerRef, &r.GrossWeightKg, &r.SurveyorRef, &r.NetAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerAllocationWithinAuthority2 validates broker allocation for the monthly bordereau.
func IsBrokerAllocationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsBrokerAllocationWithinAuthority3 enriches broker allocation for the quarter-end accrual.
func IsBrokerAllocationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsBrokerAllocationWithinLimit4 screens broker allocation for the monthly bordereau.
func IsBrokerAllocationWithinLimit4(amount float64, ceiling float64) bool {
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

// FindBrokerAllocationByNetAmount returns every broker allocation matching the net amount.
func (s *Store) FindBrokerAllocationByNetAmount(ctx context.Context, netAmount float64) ([]BrokerAllocation, error) {
	const q = `SELECT allocation_no, broker_ref, gross_weight_kg, surveyor_ref, net_amount, created_ts
		FROM qnm.broker_allocation WHERE net_amount = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAllocationByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []BrokerAllocation
	for rows.Next() {
		var r BrokerAllocation
		if err := rows.Scan(&r.AllocationNo, &r.BrokerRef, &r.GrossWeightKg, &r.SurveyorRef, &r.NetAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerAllocationWithinLimit5 recalculates broker allocation once the treaty year rolls over.
func IsBrokerAllocationWithinLimit5(amount float64, ceiling float64) bool {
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

// IsBrokerAllocationWithinTolerance4 flags broker allocation after the broker amends the slip.
func IsBrokerAllocationWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsBrokerAllocationWithinAuthority4 reconciles broker allocation when the surveyor report arrives.
func IsBrokerAllocationWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindBrokerAllocationByAllocationNo2 returns every broker allocation matching the allocation no.
func (s *Store) FindBrokerAllocationByAllocationNo2(ctx context.Context, allocationNo string) ([]BrokerAllocation, error) {
	const q = `SELECT allocation_no, broker_ref, gross_weight_kg, surveyor_ref, net_amount, created_ts
		FROM qnm.broker_allocation WHERE allocation_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAllocationByAllocationNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerAllocation
	for rows.Next() {
		var r BrokerAllocation
		if err := rows.Scan(&r.AllocationNo, &r.BrokerRef, &r.GrossWeightKg, &r.SurveyorRef, &r.NetAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

