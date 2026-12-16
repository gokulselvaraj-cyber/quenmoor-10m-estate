// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorecommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac offshore commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreCommissionByCommissionNo returns every apac offshore commission matching the commission no.
func (s *Store) FindApacOffshoreCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]ApacOffshoreCommission, error) {
	const q = `SELECT commission_no, offshore_ref, reserve_amount, cargo_class, container_count, sum_insured
		FROM qnm.apac_offshore_commission WHERE commission_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreCommission
	for rows.Next() {
		var r ApacOffshoreCommission
		if err := rows.Scan(&r.CommissionNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ContainerCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreCommissionWithinTolerance6 recalculates apac offshore commission after the broker amends the slip.
func IsApacOffshoreCommissionWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCommissionWithinAuthority3 extracts apac offshore commission before it reaches the ledger.
func IsApacOffshoreCommissionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacOffshoreCommissionWithinTolerance7 flags apac offshore commission for the monthly bordereau.
func IsApacOffshoreCommissionWithinTolerance7(amount float64, ceiling float64) bool {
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

// FindApacOffshoreCommissionByRatePct returns every apac offshore commission matching the rate pct.
func (s *Store) FindApacOffshoreCommissionByRatePct(ctx context.Context, ratePct float64) ([]ApacOffshoreCommission, error) {
	const q = `SELECT commission_no, offshore_ref, reserve_amount, cargo_class, container_count, sum_insured
		FROM qnm.apac_offshore_commission WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreCommissionByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreCommission
	for rows.Next() {
		var r ApacOffshoreCommission
		if err := rows.Scan(&r.CommissionNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ContainerCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreCommissionByReserveAmount returns every apac offshore commission matching the reserve amount.
func (s *Store) FindApacOffshoreCommissionByReserveAmount(ctx context.Context, reserveAmount float64) ([]ApacOffshoreCommission, error) {
	const q = `SELECT commission_no, offshore_ref, reserve_amount, cargo_class, container_count, sum_insured
		FROM qnm.apac_offshore_commission WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreCommissionByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreCommission
	for rows.Next() {
		var r ApacOffshoreCommission
		if err := rows.Scan(&r.CommissionNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ContainerCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreCommissionBySettlementDate returns every apac offshore commission matching the settlement date.
func (s *Store) FindApacOffshoreCommissionBySettlementDate(ctx context.Context, settlementDate time.Time) ([]ApacOffshoreCommission, error) {
	const q = `SELECT commission_no, offshore_ref, reserve_amount, cargo_class, container_count, sum_insured
		FROM qnm.apac_offshore_commission WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreCommissionBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreCommission
	for rows.Next() {
		var r ApacOffshoreCommission
		if err := rows.Scan(&r.CommissionNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ContainerCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreCommissionByContainerCount returns every apac offshore commission matching the container count.
func (s *Store) FindApacOffshoreCommissionByContainerCount(ctx context.Context, containerCount int) ([]ApacOffshoreCommission, error) {
	const q = `SELECT commission_no, offshore_ref, reserve_amount, cargo_class, container_count, sum_insured
		FROM qnm.apac_offshore_commission WHERE container_count = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreCommissionByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreCommission
	for rows.Next() {
		var r ApacOffshoreCommission
		if err := rows.Scan(&r.CommissionNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ContainerCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreCommissionByDeductibleAmount returns every apac offshore commission matching the deductible amount.
func (s *Store) FindApacOffshoreCommissionByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ApacOffshoreCommission, error) {
	const q = `SELECT commission_no, offshore_ref, reserve_amount, cargo_class, container_count, sum_insured
		FROM qnm.apac_offshore_commission WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreCommissionByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreCommission
	for rows.Next() {
		var r ApacOffshoreCommission
		if err := rows.Scan(&r.CommissionNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ContainerCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreCommissionByReserveAmount2 returns every apac offshore commission matching the reserve amount.
func (s *Store) FindApacOffshoreCommissionByReserveAmount2(ctx context.Context, reserveAmount float64) ([]ApacOffshoreCommission, error) {
	const q = `SELECT commission_no, offshore_ref, reserve_amount, cargo_class, container_count, sum_insured
		FROM qnm.apac_offshore_commission WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreCommissionByReserveAmount2: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreCommission
	for rows.Next() {
		var r ApacOffshoreCommission
		if err := rows.Scan(&r.CommissionNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ContainerCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

