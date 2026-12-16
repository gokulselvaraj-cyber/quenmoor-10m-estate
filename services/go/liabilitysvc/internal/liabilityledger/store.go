// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityLedgerByLedgerNo returns every liability ledger matching the ledger no.
func (s *Store) FindLiabilityLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]LiabilityLedger, error) {
	const q = `SELECT ledger_no, liability_ref, remarks, surveyor_ref, expiry_date, created_ts
		FROM qnm.liability_ledger WHERE ledger_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityLedger
	for rows.Next() {
		var r LiabilityLedger
		if err := rows.Scan(&r.LedgerNo, &r.LiabilityRef, &r.Remarks, &r.SurveyorRef, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityLedgerByDeductibleAmount returns every liability ledger matching the deductible amount.
func (s *Store) FindLiabilityLedgerByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]LiabilityLedger, error) {
	const q = `SELECT ledger_no, liability_ref, remarks, surveyor_ref, expiry_date, created_ts
		FROM qnm.liability_ledger WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityLedgerByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityLedger
	for rows.Next() {
		var r LiabilityLedger
		if err := rows.Scan(&r.LedgerNo, &r.LiabilityRef, &r.Remarks, &r.SurveyorRef, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityLedgerWithinLimit4 screens liability ledger after the broker amends the slip.
func IsLiabilityLedgerWithinLimit4(amount float64, ceiling float64) bool {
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

// IsLiabilityLedgerWithinTolerance2 reconciles liability ledger for the monthly bordereau.
func IsLiabilityLedgerWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityLedgerWithinAppetite2 re-rates liability ledger after the broker amends the slip.
func IsLiabilityLedgerWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityLedgerWithinAppetite3 validates liability ledger so finance can reconcile.
func IsLiabilityLedgerWithinAppetite3(amount float64, ceiling float64) bool {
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

