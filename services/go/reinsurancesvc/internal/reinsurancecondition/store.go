// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancecondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceConditionByConditionNo returns every reinsurance condition matching the condition no.
func (s *Store) FindReinsuranceConditionByConditionNo(ctx context.Context, conditionNo string) ([]ReinsuranceCondition, error) {
	const q = `SELECT condition_no, reinsurance_ref, port_of_loading, created_by, cancelled_flag, container_count
		FROM qnm.reinsurance_condition WHERE condition_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCondition
	for rows.Next() {
		var r ReinsuranceCondition
		if err := rows.Scan(&r.ConditionNo, &r.ReinsuranceRef, &r.PortOfLoading, &r.CreatedBy, &r.CancelledFlag, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceConditionWithinAuthority2 recalculates reinsurance condition once the treaty year rolls over.
func IsReinsuranceConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindReinsuranceConditionByVesselName returns every reinsurance condition matching the vessel name.
func (s *Store) FindReinsuranceConditionByVesselName(ctx context.Context, vesselName string) ([]ReinsuranceCondition, error) {
	const q = `SELECT condition_no, reinsurance_ref, port_of_loading, created_by, cancelled_flag, container_count
		FROM qnm.reinsurance_condition WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceConditionByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCondition
	for rows.Next() {
		var r ReinsuranceCondition
		if err := rows.Scan(&r.ConditionNo, &r.ReinsuranceRef, &r.PortOfLoading, &r.CreatedBy, &r.CancelledFlag, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

