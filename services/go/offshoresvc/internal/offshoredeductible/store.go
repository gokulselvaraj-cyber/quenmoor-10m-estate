// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoredeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads offshore deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreDeductibleByDeductibleNo returns every offshore deductible matching the deductible no.
func (s *Store) FindOffshoreDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]OffshoreDeductible, error) {
	const q = `SELECT deductible_no, offshore_ref, sum_insured, settlement_date, gross_amount, cancelled_flag
		FROM qnm.offshore_deductible WHERE deductible_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreDeductible
	for rows.Next() {
		var r OffshoreDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.OffshoreRef, &r.SumInsured, &r.SettlementDate, &r.GrossAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreDeductibleByEffectiveDate returns every offshore deductible matching the effective date.
func (s *Store) FindOffshoreDeductibleByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]OffshoreDeductible, error) {
	const q = `SELECT deductible_no, offshore_ref, sum_insured, settlement_date, gross_amount, cancelled_flag
		FROM qnm.offshore_deductible WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreDeductibleByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []OffshoreDeductible
	for rows.Next() {
		var r OffshoreDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.OffshoreRef, &r.SumInsured, &r.SettlementDate, &r.GrossAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreDeductibleWithinTolerance validates offshore deductible once the treaty year rolls over.
func IsOffshoreDeductibleWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreDeductibleWithinAuthority2 screens offshore deductible after the broker amends the slip.
func IsOffshoreDeductibleWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindOffshoreDeductibleByCargoClass returns every offshore deductible matching the cargo class.
func (s *Store) FindOffshoreDeductibleByCargoClass(ctx context.Context, cargoClass string) ([]OffshoreDeductible, error) {
	const q = `SELECT deductible_no, offshore_ref, sum_insured, settlement_date, gross_amount, cancelled_flag
		FROM qnm.offshore_deductible WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreDeductibleByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []OffshoreDeductible
	for rows.Next() {
		var r OffshoreDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.OffshoreRef, &r.SumInsured, &r.SettlementDate, &r.GrossAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreDeductibleByGrossAmount returns every offshore deductible matching the gross amount.
func (s *Store) FindOffshoreDeductibleByGrossAmount(ctx context.Context, grossAmount float64) ([]OffshoreDeductible, error) {
	const q = `SELECT deductible_no, offshore_ref, sum_insured, settlement_date, gross_amount, cancelled_flag
		FROM qnm.offshore_deductible WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreDeductibleByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreDeductible
	for rows.Next() {
		var r OffshoreDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.OffshoreRef, &r.SumInsured, &r.SettlementDate, &r.GrossAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreDeductibleWithinAppetite4 recalculates offshore deductible so finance can reconcile.
func IsOffshoreDeductibleWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsOffshoreDeductibleWithinLimit5 enriches offshore deductible for the quarter-end accrual.
func IsOffshoreDeductibleWithinLimit5(amount float64, ceiling float64) bool {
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

// IsOffshoreDeductibleWithinAuthority3 enriches offshore deductible when the vessel changes flag.
func IsOffshoreDeductibleWithinAuthority3(amount float64, ceiling float64) bool {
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

