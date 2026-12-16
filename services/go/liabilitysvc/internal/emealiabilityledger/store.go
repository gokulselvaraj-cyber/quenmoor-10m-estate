// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityLedgerByLedgerNo returns every emea liability ledger matching the ledger no.
func (s *Store) FindEmeaLiabilityLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]EmeaLiabilityLedger, error) {
	const q = `SELECT ledger_no, liability_ref, cancelled_flag, updated_ts, effective_date, tax_amount
		FROM qnm.emea_liability_ledger WHERE ledger_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityLedger
	for rows.Next() {
		var r EmeaLiabilityLedger
		if err := rows.Scan(&r.LedgerNo, &r.LiabilityRef, &r.CancelledFlag, &r.UpdatedTs, &r.EffectiveDate, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityLedgerWithinAppetite6 enriches emea liability ledger for sanction screening.
func IsEmeaLiabilityLedgerWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityLedgerWithinAuthority3 allocates emea liability ledger for the quarter-end accrual.
func IsEmeaLiabilityLedgerWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityLedgerByTaxAmount returns every emea liability ledger matching the tax amount.
func (s *Store) FindEmeaLiabilityLedgerByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaLiabilityLedger, error) {
	const q = `SELECT ledger_no, liability_ref, cancelled_flag, updated_ts, effective_date, tax_amount
		FROM qnm.emea_liability_ledger WHERE tax_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityLedgerByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityLedger
	for rows.Next() {
		var r EmeaLiabilityLedger
		if err := rows.Scan(&r.LedgerNo, &r.LiabilityRef, &r.CancelledFlag, &r.UpdatedTs, &r.EffectiveDate, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

