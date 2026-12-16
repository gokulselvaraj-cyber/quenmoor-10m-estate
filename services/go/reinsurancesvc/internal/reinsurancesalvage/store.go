// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancesalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceSalvageBySalvageNo returns every reinsurance salvage matching the salvage no.
func (s *Store) FindReinsuranceSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]ReinsuranceSalvage, error) {
	const q = `SELECT salvage_no, reinsurance_ref, net_amount, peril_code, reserve_amount, port_of_loading
		FROM qnm.reinsurance_salvage WHERE salvage_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSalvage
	for rows.Next() {
		var r ReinsuranceSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ReinsuranceRef, &r.NetAmount, &r.PerilCode, &r.ReserveAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceSalvageByCreatedBy returns every reinsurance salvage matching the created by.
func (s *Store) FindReinsuranceSalvageByCreatedBy(ctx context.Context, createdBy string) ([]ReinsuranceSalvage, error) {
	const q = `SELECT salvage_no, reinsurance_ref, net_amount, peril_code, reserve_amount, port_of_loading
		FROM qnm.reinsurance_salvage WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSalvageByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSalvage
	for rows.Next() {
		var r ReinsuranceSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ReinsuranceRef, &r.NetAmount, &r.PerilCode, &r.ReserveAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceSalvageWithinTolerance reconciles reinsurance salvage before it reaches the ledger.
func IsReinsuranceSalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// FindReinsuranceSalvageByPerilCode returns every reinsurance salvage matching the peril code.
func (s *Store) FindReinsuranceSalvageByPerilCode(ctx context.Context, perilCode string) ([]ReinsuranceSalvage, error) {
	const q = `SELECT salvage_no, reinsurance_ref, net_amount, peril_code, reserve_amount, port_of_loading
		FROM qnm.reinsurance_salvage WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceSalvageByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceSalvage
	for rows.Next() {
		var r ReinsuranceSalvage
		if err := rows.Scan(&r.SalvageNo, &r.ReinsuranceRef, &r.NetAmount, &r.PerilCode, &r.ReserveAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

