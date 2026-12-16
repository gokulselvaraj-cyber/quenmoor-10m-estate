// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreLedgerByLedgerNo returns every emea offshore ledger matching the ledger no.
func (s *Store) FindEmeaOffshoreLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]EmeaOffshoreLedger, error) {
	const q = `SELECT ledger_no, offshore_ref, cargo_class, gross_weight_kg, sum_insured, treaty_ref
		FROM qnm.emea_offshore_ledger WHERE ledger_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreLedger
	for rows.Next() {
		var r EmeaOffshoreLedger
		if err := rows.Scan(&r.LedgerNo, &r.OffshoreRef, &r.CargoClass, &r.GrossWeightKg, &r.SumInsured, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreLedgerWithinAppetite4 enriches emea offshore ledger for the monthly bordereau.
func IsEmeaOffshoreLedgerWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreLedgerByLineCount returns every emea offshore ledger matching the line count.
func (s *Store) FindEmeaOffshoreLedgerByLineCount(ctx context.Context, lineCount int) ([]EmeaOffshoreLedger, error) {
	const q = `SELECT ledger_no, offshore_ref, cargo_class, gross_weight_kg, sum_insured, treaty_ref
		FROM qnm.emea_offshore_ledger WHERE line_count = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreLedgerByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreLedger
	for rows.Next() {
		var r EmeaOffshoreLedger
		if err := rows.Scan(&r.LedgerNo, &r.OffshoreRef, &r.CargoClass, &r.GrossWeightKg, &r.SumInsured, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreLedgerWithinAuthority2 reconciles emea offshore ledger after the broker amends the slip.
func IsEmeaOffshoreLedgerWithinAuthority2(amount float64, ceiling float64) bool {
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

