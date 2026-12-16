// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoredeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreDeductibleByDeductibleNo returns every emea offshore deductible matching the deductible no.
func (s *Store) FindEmeaOffshoreDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]EmeaOffshoreDeductible, error) {
	const q = `SELECT deductible_no, offshore_ref, quantity, peril_code, settlement_date, gross_weight_kg
		FROM qnm.emea_offshore_deductible WHERE deductible_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreDeductible
	for rows.Next() {
		var r EmeaOffshoreDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.OffshoreRef, &r.Quantity, &r.PerilCode, &r.SettlementDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreDeductibleByQuantity returns every emea offshore deductible matching the quantity.
func (s *Store) FindEmeaOffshoreDeductibleByQuantity(ctx context.Context, quantity int) ([]EmeaOffshoreDeductible, error) {
	const q = `SELECT deductible_no, offshore_ref, quantity, peril_code, settlement_date, gross_weight_kg
		FROM qnm.emea_offshore_deductible WHERE quantity = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreDeductibleByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreDeductible
	for rows.Next() {
		var r EmeaOffshoreDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.OffshoreRef, &r.Quantity, &r.PerilCode, &r.SettlementDate, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreDeductibleWithinLimit5 posts emea offshore deductible for the quarter-end accrual.
func IsEmeaOffshoreDeductibleWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreDeductibleWithinLimit6 enriches emea offshore deductible before it reaches the ledger.
func IsEmeaOffshoreDeductibleWithinLimit6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

