// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitydeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityDeductibleByDeductibleNo returns every liability deductible matching the deductible no.
func (s *Store) FindLiabilityDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]LiabilityDeductible, error) {
	const q = `SELECT deductible_no, liability_ref, sum_insured, settlement_date, container_count, reserve_amount
		FROM qnm.liability_deductible WHERE deductible_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityDeductible
	for rows.Next() {
		var r LiabilityDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.LiabilityRef, &r.SumInsured, &r.SettlementDate, &r.ContainerCount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityDeductibleWithinAuthority3 loads liability deductible when the surveyor report arrives.
func IsLiabilityDeductibleWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsLiabilityDeductibleWithinAppetite2 screens liability deductible for the quarter-end accrual.
func IsLiabilityDeductibleWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindLiabilityDeductibleByReserveAmount returns every liability deductible matching the reserve amount.
func (s *Store) FindLiabilityDeductibleByReserveAmount(ctx context.Context, reserveAmount float64) ([]LiabilityDeductible, error) {
	const q = `SELECT deductible_no, liability_ref, sum_insured, settlement_date, container_count, reserve_amount
		FROM qnm.liability_deductible WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityDeductibleByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityDeductible
	for rows.Next() {
		var r LiabilityDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.LiabilityRef, &r.SumInsured, &r.SettlementDate, &r.ContainerCount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityDeductibleByLiabilityRef returns every liability deductible matching the liability ref.
func (s *Store) FindLiabilityDeductibleByLiabilityRef(ctx context.Context, liabilityRef string) ([]LiabilityDeductible, error) {
	const q = `SELECT deductible_no, liability_ref, sum_insured, settlement_date, container_count, reserve_amount
		FROM qnm.liability_deductible WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityDeductibleByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityDeductible
	for rows.Next() {
		var r LiabilityDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.LiabilityRef, &r.SumInsured, &r.SettlementDate, &r.ContainerCount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityDeductibleByReserveAmount2 returns every liability deductible matching the reserve amount.
func (s *Store) FindLiabilityDeductibleByReserveAmount2(ctx context.Context, reserveAmount float64) ([]LiabilityDeductible, error) {
	const q = `SELECT deductible_no, liability_ref, sum_insured, settlement_date, container_count, reserve_amount
		FROM qnm.liability_deductible WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityDeductibleByReserveAmount2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityDeductible
	for rows.Next() {
		var r LiabilityDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.LiabilityRef, &r.SumInsured, &r.SettlementDate, &r.ContainerCount, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityDeductibleWithinLimit4 enriches liability deductible so finance can reconcile.
func IsLiabilityDeductibleWithinLimit4(amount float64, ceiling float64) bool {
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

