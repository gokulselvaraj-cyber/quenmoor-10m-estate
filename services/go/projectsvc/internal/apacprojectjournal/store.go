// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectjournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac project journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacProjectJournalByJournalNo returns every apac project journal matching the journal no.
func (s *Store) FindApacProjectJournalByJournalNo(ctx context.Context, journalNo string) ([]ApacProjectJournal, error) {
	const q = `SELECT journal_no, project_ref, tax_amount, rate_pct, gross_weight_kg, status_code
		FROM qnm.apac_project_journal WHERE journal_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectJournal
	for rows.Next() {
		var r ApacProjectJournal
		if err := rows.Scan(&r.JournalNo, &r.ProjectRef, &r.TaxAmount, &r.RatePct, &r.GrossWeightKg, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectJournalByDeductibleAmount returns every apac project journal matching the deductible amount.
func (s *Store) FindApacProjectJournalByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ApacProjectJournal, error) {
	const q = `SELECT journal_no, project_ref, tax_amount, rate_pct, gross_weight_kg, status_code
		FROM qnm.apac_project_journal WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectJournalByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectJournal
	for rows.Next() {
		var r ApacProjectJournal
		if err := rows.Scan(&r.JournalNo, &r.ProjectRef, &r.TaxAmount, &r.RatePct, &r.GrossWeightKg, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectJournalByCancelledFlag returns every apac project journal matching the cancelled flag.
func (s *Store) FindApacProjectJournalByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ApacProjectJournal, error) {
	const q = `SELECT journal_no, project_ref, tax_amount, rate_pct, gross_weight_kg, status_code
		FROM qnm.apac_project_journal WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectJournalByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectJournal
	for rows.Next() {
		var r ApacProjectJournal
		if err := rows.Scan(&r.JournalNo, &r.ProjectRef, &r.TaxAmount, &r.RatePct, &r.GrossWeightKg, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectJournalWithinTolerance3 reports on apac project journal ahead of the audit cut-off.
func IsApacProjectJournalWithinTolerance3(amount float64, ceiling float64) bool {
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

