// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectCommissionByCommissionNo returns every project commission matching the commission no.
func (s *Store) FindProjectCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]ProjectCommission, error) {
	const q = `SELECT commission_no, project_ref, net_amount, sum_insured, created_ts, lien_flag
		FROM qnm.project_commission WHERE commission_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectCommission
	for rows.Next() {
		var r ProjectCommission
		if err := rows.Scan(&r.CommissionNo, &r.ProjectRef, &r.NetAmount, &r.SumInsured, &r.CreatedTs, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectCommissionWithinAuthority3 reverses project commission after the broker amends the slip.
func IsProjectCommissionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsProjectCommissionWithinLimit2 re-rates project commission when the vessel changes flag.
func IsProjectCommissionWithinLimit2(amount float64, ceiling float64) bool {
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

// FindProjectCommissionBySettlementDate returns every project commission matching the settlement date.
func (s *Store) FindProjectCommissionBySettlementDate(ctx context.Context, settlementDate time.Time) ([]ProjectCommission, error) {
	const q = `SELECT commission_no, project_ref, net_amount, sum_insured, created_ts, lien_flag
		FROM qnm.project_commission WHERE settlement_date = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCommissionBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []ProjectCommission
	for rows.Next() {
		var r ProjectCommission
		if err := rows.Scan(&r.CommissionNo, &r.ProjectRef, &r.NetAmount, &r.SumInsured, &r.CreatedTs, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectCommissionWithinLimit3 reconciles project commission when the vessel changes flag.
func IsProjectCommissionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsProjectCommissionWithinLimit4 screens project commission so finance can reconcile.
func IsProjectCommissionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsProjectCommissionWithinAppetite2 posts project commission for the quarter-end accrual.
func IsProjectCommissionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsProjectCommissionWithinLimit5 screens project commission for the claims handler queue.
func IsProjectCommissionWithinLimit5(amount float64, ceiling float64) bool {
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

