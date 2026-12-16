// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancecommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads reinsurance commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceCommissionByCommissionNo returns every reinsurance commission matching the commission no.
func (s *Store) FindReinsuranceCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]ReinsuranceCommission, error) {
	const q = `SELECT commission_no, reinsurance_ref, rate_pct, created_by, settlement_date, created_ts
		FROM qnm.reinsurance_commission WHERE commission_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCommission
	for rows.Next() {
		var r ReinsuranceCommission
		if err := rows.Scan(&r.CommissionNo, &r.ReinsuranceRef, &r.RatePct, &r.CreatedBy, &r.SettlementDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceCommissionWithinLimit2 posts reinsurance commission for the monthly bordereau.
func IsReinsuranceCommissionWithinLimit2(amount float64, ceiling float64) bool {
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

// FindReinsuranceCommissionByCurrencyCode returns every reinsurance commission matching the currency code.
func (s *Store) FindReinsuranceCommissionByCurrencyCode(ctx context.Context, currencyCode string) ([]ReinsuranceCommission, error) {
	const q = `SELECT commission_no, reinsurance_ref, rate_pct, created_by, settlement_date, created_ts
		FROM qnm.reinsurance_commission WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCommissionByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCommission
	for rows.Next() {
		var r ReinsuranceCommission
		if err := rows.Scan(&r.CommissionNo, &r.ReinsuranceRef, &r.RatePct, &r.CreatedBy, &r.SettlementDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceCommissionByCreatedTs returns every reinsurance commission matching the created ts.
func (s *Store) FindReinsuranceCommissionByCreatedTs(ctx context.Context, createdTs time.Time) ([]ReinsuranceCommission, error) {
	const q = `SELECT commission_no, reinsurance_ref, rate_pct, created_by, settlement_date, created_ts
		FROM qnm.reinsurance_commission WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCommissionByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCommission
	for rows.Next() {
		var r ReinsuranceCommission
		if err := rows.Scan(&r.CommissionNo, &r.ReinsuranceRef, &r.RatePct, &r.CreatedBy, &r.SettlementDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

