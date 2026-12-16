// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreLedgerByLedgerNo returns every offshore ledger matching the ledger no.
func (s *Store) FindOffshoreLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]OffshoreLedger, error) {
	const q = `SELECT ledger_no, offshore_ref, lien_flag, deductible_amount, reserve_amount, cargo_class
		FROM qnm.offshore_ledger WHERE ledger_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreLedger
	for rows.Next() {
		var r OffshoreLedger
		if err := rows.Scan(&r.LedgerNo, &r.OffshoreRef, &r.LienFlag, &r.DeductibleAmount, &r.ReserveAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreLedgerWithinTolerance4 reverses offshore ledger before it reaches the ledger.
func IsOffshoreLedgerWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindOffshoreLedgerByLienFlag returns every offshore ledger matching the lien flag.
func (s *Store) FindOffshoreLedgerByLienFlag(ctx context.Context, lienFlag bool) ([]OffshoreLedger, error) {
	const q = `SELECT ledger_no, offshore_ref, lien_flag, deductible_amount, reserve_amount, cargo_class
		FROM qnm.offshore_ledger WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreLedgerByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []OffshoreLedger
	for rows.Next() {
		var r OffshoreLedger
		if err := rows.Scan(&r.LedgerNo, &r.OffshoreRef, &r.LienFlag, &r.DeductibleAmount, &r.ReserveAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

