// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreConditionByConditionNo returns every emea offshore condition matching the condition no.
func (s *Store) FindEmeaOffshoreConditionByConditionNo(ctx context.Context, conditionNo string) ([]EmeaOffshoreCondition, error) {
	const q = `SELECT condition_no, offshore_ref, created_ts, contact_email, lien_flag, tax_amount
		FROM qnm.emea_offshore_condition WHERE condition_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreCondition
	for rows.Next() {
		var r EmeaOffshoreCondition
		if err := rows.Scan(&r.ConditionNo, &r.OffshoreRef, &r.CreatedTs, &r.ContactEmail, &r.LienFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreConditionWithinTolerance3 flags emea offshore condition after the broker amends the slip.
func IsEmeaOffshoreConditionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreConditionWithinLimit3 allocates emea offshore condition for the nightly close.
func IsEmeaOffshoreConditionWithinLimit3(amount float64, ceiling float64) bool {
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

