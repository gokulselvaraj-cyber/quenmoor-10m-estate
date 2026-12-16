// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitycondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityConditionByConditionNo returns every liability condition matching the condition no.
func (s *Store) FindLiabilityConditionByConditionNo(ctx context.Context, conditionNo string) ([]LiabilityCondition, error) {
	const q = `SELECT condition_no, liability_ref, broker_ref, approved_flag, created_ts, priority
		FROM qnm.liability_condition WHERE condition_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCondition
	for rows.Next() {
		var r LiabilityCondition
		if err := rows.Scan(&r.ConditionNo, &r.LiabilityRef, &r.BrokerRef, &r.ApprovedFlag, &r.CreatedTs, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityConditionWithinLimit4 extracts liability condition for sanction screening.
func IsLiabilityConditionWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsLiabilityConditionWithinAppetite3 validates liability condition for sanction screening.
func IsLiabilityConditionWithinAppetite3(amount float64, ceiling float64) bool {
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

