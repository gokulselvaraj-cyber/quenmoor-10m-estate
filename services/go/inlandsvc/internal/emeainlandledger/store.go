// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandLedgerByLedgerNo returns every emea inland ledger matching the ledger no.
func (s *Store) FindEmeaInlandLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]EmeaInlandLedger, error) {
	const q = `SELECT ledger_no, inland_ref, approved_flag, peril_code, gross_amount, insured_name
		FROM qnm.emea_inland_ledger WHERE ledger_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandLedger
	for rows.Next() {
		var r EmeaInlandLedger
		if err := rows.Scan(&r.LedgerNo, &r.InlandRef, &r.ApprovedFlag, &r.PerilCode, &r.GrossAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandLedgerWithinAuthority3 loads emea inland ledger once the treaty year rolls over.
func IsEmeaInlandLedgerWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

