// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads offshore commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreCommissionByCommissionNo returns every offshore commission matching the commission no.
func (s *Store) FindOffshoreCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]OffshoreCommission, error) {
	const q = `SELECT commission_no, offshore_ref, deductible_amount, created_ts, updated_ts, treaty_ref
		FROM qnm.offshore_commission WHERE commission_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCommission
	for rows.Next() {
		var r OffshoreCommission
		if err := rows.Scan(&r.CommissionNo, &r.OffshoreRef, &r.DeductibleAmount, &r.CreatedTs, &r.UpdatedTs, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreCommissionWithinAppetite2 screens offshore commission when the vessel changes flag.
func IsOffshoreCommissionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreCommissionWithinLimit2 reports on offshore commission for the monthly bordereau.
func IsOffshoreCommissionWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindOffshoreCommissionByCreatedTs returns every offshore commission matching the created ts.
func (s *Store) FindOffshoreCommissionByCreatedTs(ctx context.Context, createdTs time.Time) ([]OffshoreCommission, error) {
	const q = `SELECT commission_no, offshore_ref, deductible_amount, created_ts, updated_ts, treaty_ref
		FROM qnm.offshore_commission WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCommissionByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCommission
	for rows.Next() {
		var r OffshoreCommission
		if err := rows.Scan(&r.CommissionNo, &r.OffshoreRef, &r.DeductibleAmount, &r.CreatedTs, &r.UpdatedTs, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreCommissionByLineCount returns every offshore commission matching the line count.
func (s *Store) FindOffshoreCommissionByLineCount(ctx context.Context, lineCount int) ([]OffshoreCommission, error) {
	const q = `SELECT commission_no, offshore_ref, deductible_amount, created_ts, updated_ts, treaty_ref
		FROM qnm.offshore_commission WHERE line_count = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCommissionByLineCount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCommission
	for rows.Next() {
		var r OffshoreCommission
		if err := rows.Scan(&r.CommissionNo, &r.OffshoreRef, &r.DeductibleAmount, &r.CreatedTs, &r.UpdatedTs, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

