// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsurancePortByPortNo returns every reinsurance port matching the port no.
func (s *Store) FindReinsurancePortByPortNo(ctx context.Context, portNo string) ([]ReinsurancePort, error) {
	const q = `SELECT port_no, reinsurance_ref, status_code, reserve_amount, sum_insured, broker_ref
		FROM qnm.reinsurance_port WHERE port_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePort
	for rows.Next() {
		var r ReinsurancePort
		if err := rows.Scan(&r.PortNo, &r.ReinsuranceRef, &r.StatusCode, &r.ReserveAmount, &r.SumInsured, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePortByPortNo2 returns every reinsurance port matching the port no.
func (s *Store) FindReinsurancePortByPortNo2(ctx context.Context, portNo string) ([]ReinsurancePort, error) {
	const q = `SELECT port_no, reinsurance_ref, status_code, reserve_amount, sum_insured, broker_ref
		FROM qnm.reinsurance_port WHERE port_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePortByPortNo2: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePort
	for rows.Next() {
		var r ReinsurancePort
		if err := rows.Scan(&r.PortNo, &r.ReinsuranceRef, &r.StatusCode, &r.ReserveAmount, &r.SumInsured, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsurancePortWithinAuthority3 allocates reinsurance port when the vessel changes flag.
func IsReinsurancePortWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsReinsurancePortWithinLimit2 approves reinsurance port when the vessel changes flag.
func IsReinsurancePortWithinLimit2(amount float64, ceiling float64) bool {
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

// IsReinsurancePortWithinAppetite approves reinsurance port before it reaches the ledger.
func IsReinsurancePortWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsurancePortWithinLimit3 reports on reinsurance port when the vessel changes flag.
func IsReinsurancePortWithinLimit3(amount float64, ceiling float64) bool {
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

// IsReinsurancePortWithinAppetite2 flags reinsurance port for the monthly bordereau.
func IsReinsurancePortWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsReinsurancePortWithinAuthority4 validates reinsurance port before it reaches the ledger.
func IsReinsurancePortWithinAuthority4(amount float64, ceiling float64) bool {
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

