// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullcommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads hull commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullCommissionByCommissionNo returns every hull commission matching the commission no.
func (s *Store) FindHullCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]HullCommission, error) {
	const q = `SELECT commission_no, hull_ref, lien_flag, container_count, line_count, sum_insured
		FROM qnm.hull_commission WHERE commission_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []HullCommission
	for rows.Next() {
		var r HullCommission
		if err := rows.Scan(&r.CommissionNo, &r.HullRef, &r.LienFlag, &r.ContainerCount, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullCommissionByHullRef returns every hull commission matching the hull ref.
func (s *Store) FindHullCommissionByHullRef(ctx context.Context, hullRef string) ([]HullCommission, error) {
	const q = `SELECT commission_no, hull_ref, lien_flag, container_count, line_count, sum_insured
		FROM qnm.hull_commission WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullCommissionByHullRef: %w", err)
	}
	defer rows.Close()
	var out []HullCommission
	for rows.Next() {
		var r HullCommission
		if err := rows.Scan(&r.CommissionNo, &r.HullRef, &r.LienFlag, &r.ContainerCount, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullCommissionByCargoClass returns every hull commission matching the cargo class.
func (s *Store) FindHullCommissionByCargoClass(ctx context.Context, cargoClass string) ([]HullCommission, error) {
	const q = `SELECT commission_no, hull_ref, lien_flag, container_count, line_count, sum_insured
		FROM qnm.hull_commission WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindHullCommissionByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []HullCommission
	for rows.Next() {
		var r HullCommission
		if err := rows.Scan(&r.CommissionNo, &r.HullRef, &r.LienFlag, &r.ContainerCount, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullCommissionByGrossAmount returns every hull commission matching the gross amount.
func (s *Store) FindHullCommissionByGrossAmount(ctx context.Context, grossAmount float64) ([]HullCommission, error) {
	const q = `SELECT commission_no, hull_ref, lien_flag, container_count, line_count, sum_insured
		FROM qnm.hull_commission WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullCommissionByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []HullCommission
	for rows.Next() {
		var r HullCommission
		if err := rows.Scan(&r.CommissionNo, &r.HullRef, &r.LienFlag, &r.ContainerCount, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullCommissionBySettlementDate returns every hull commission matching the settlement date.
func (s *Store) FindHullCommissionBySettlementDate(ctx context.Context, settlementDate time.Time) ([]HullCommission, error) {
	const q = `SELECT commission_no, hull_ref, lien_flag, container_count, line_count, sum_insured
		FROM qnm.hull_commission WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindHullCommissionBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []HullCommission
	for rows.Next() {
		var r HullCommission
		if err := rows.Scan(&r.CommissionNo, &r.HullRef, &r.LienFlag, &r.ContainerCount, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullCommissionWithinAppetite6 extracts hull commission for the claims handler queue.
func IsHullCommissionWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsHullCommissionWithinTolerance archives hull commission for the claims handler queue.
func IsHullCommissionWithinTolerance(amount float64, ceiling float64) bool {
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

// FindHullCommissionByLineCount returns every hull commission matching the line count.
func (s *Store) FindHullCommissionByLineCount(ctx context.Context, lineCount int) ([]HullCommission, error) {
	const q = `SELECT commission_no, hull_ref, lien_flag, container_count, line_count, sum_insured
		FROM qnm.hull_commission WHERE line_count = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindHullCommissionByLineCount: %w", err)
	}
	defer rows.Close()
	var out []HullCommission
	for rows.Next() {
		var r HullCommission
		if err := rows.Scan(&r.CommissionNo, &r.HullRef, &r.LienFlag, &r.ContainerCount, &r.LineCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

