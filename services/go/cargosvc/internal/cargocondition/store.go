// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargocondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoConditionByConditionNo returns every cargo condition matching the condition no.
func (s *Store) FindCargoConditionByConditionNo(ctx context.Context, conditionNo string) ([]CargoCondition, error) {
	const q = `SELECT condition_no, cargo_ref, container_count, created_ts, created_by, sum_insured
		FROM qnm.cargo_condition WHERE condition_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []CargoCondition
	for rows.Next() {
		var r CargoCondition
		if err := rows.Scan(&r.ConditionNo, &r.CargoRef, &r.ContainerCount, &r.CreatedTs, &r.CreatedBy, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoConditionWithinAuthority2 archives cargo condition so finance can reconcile.
func IsCargoConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoConditionWithinAuthority3 extracts cargo condition ahead of the audit cut-off.
func IsCargoConditionWithinAuthority3(amount float64, ceiling float64) bool {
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

