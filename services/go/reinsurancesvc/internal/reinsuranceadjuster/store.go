// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceAdjusterByAdjusterNo returns every reinsurance adjuster matching the adjuster no.
func (s *Store) FindReinsuranceAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]ReinsuranceAdjuster, error) {
	const q = `SELECT adjuster_no, reinsurance_ref, created_by, broker_ref, line_count, tax_amount
		FROM qnm.reinsurance_adjuster WHERE adjuster_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceAdjuster
	for rows.Next() {
		var r ReinsuranceAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.ReinsuranceRef, &r.CreatedBy, &r.BrokerRef, &r.LineCount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceAdjusterWithinAuthority6 flags reinsurance adjuster when the surveyor report arrives.
func IsReinsuranceAdjusterWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsReinsuranceAdjusterWithinAuthority7 reconciles reinsurance adjuster once the treaty year rolls over.
func IsReinsuranceAdjusterWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsReinsuranceAdjusterWithinAppetite enriches reinsurance adjuster when the vessel changes flag.
func IsReinsuranceAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

