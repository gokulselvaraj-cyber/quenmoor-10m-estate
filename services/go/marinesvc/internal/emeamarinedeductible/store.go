// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinedeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineDeductibleByDeductibleNo returns every emea marine deductible matching the deductible no.
func (s *Store) FindEmeaMarineDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]EmeaMarineDeductible, error) {
	const q = `SELECT deductible_no, marine_ref, gross_amount, voyage_ref, settlement_date, treaty_ref
		FROM qnm.emea_marine_deductible WHERE deductible_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineDeductible
	for rows.Next() {
		var r EmeaMarineDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.MarineRef, &r.GrossAmount, &r.VoyageRef, &r.SettlementDate, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineDeductibleWithinAuthority reports on emea marine deductible ahead of the audit cut-off.
func IsEmeaMarineDeductibleWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaMarineDeductibleWithinLimit2 validates emea marine deductible for sanction screening.
func IsEmeaMarineDeductibleWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaMarineDeductibleBySettlementDate returns every emea marine deductible matching the settlement date.
func (s *Store) FindEmeaMarineDeductibleBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaMarineDeductible, error) {
	const q = `SELECT deductible_no, marine_ref, gross_amount, voyage_ref, settlement_date, treaty_ref
		FROM qnm.emea_marine_deductible WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineDeductibleBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineDeductible
	for rows.Next() {
		var r EmeaMarineDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.MarineRef, &r.GrossAmount, &r.VoyageRef, &r.SettlementDate, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

