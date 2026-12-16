// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineledger

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads marine ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineLedgerByLedgerNo returns every marine ledger matching the ledger no.
func (s *Store) FindMarineLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]MarineLedger, error) {
	const q = `SELECT ledger_no, marine_ref, broker_ref, gross_weight_kg, deductible_amount, created_by
		FROM qnm.marine_ledger WHERE ledger_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []MarineLedger
	for rows.Next() {
		var r MarineLedger
		if err := rows.Scan(&r.LedgerNo, &r.MarineRef, &r.BrokerRef, &r.GrossWeightKg, &r.DeductibleAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineLedgerBySumInsured returns every marine ledger matching the sum insured.
func (s *Store) FindMarineLedgerBySumInsured(ctx context.Context, sumInsured float64) ([]MarineLedger, error) {
	const q = `SELECT ledger_no, marine_ref, broker_ref, gross_weight_kg, deductible_amount, created_by
		FROM qnm.marine_ledger WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindMarineLedgerBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []MarineLedger
	for rows.Next() {
		var r MarineLedger
		if err := rows.Scan(&r.LedgerNo, &r.MarineRef, &r.BrokerRef, &r.GrossWeightKg, &r.DeductibleAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

