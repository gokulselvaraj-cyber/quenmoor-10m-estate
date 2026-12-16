// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargojournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac cargo journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacCargoJournalByJournalNo returns every apac cargo journal matching the journal no.
func (s *Store) FindApacCargoJournalByJournalNo(ctx context.Context, journalNo string) ([]ApacCargoJournal, error) {
	const q = `SELECT journal_no, cargo_ref, voyage_ref, gross_weight_kg, lien_flag, deductible_amount
		FROM qnm.apac_cargo_journal WHERE journal_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoJournal
	for rows.Next() {
		var r ApacCargoJournal
		if err := rows.Scan(&r.JournalNo, &r.CargoRef, &r.VoyageRef, &r.GrossWeightKg, &r.LienFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoJournalWithinTolerance5 flags apac cargo journal once the treaty year rolls over.
func IsApacCargoJournalWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacCargoJournalWithinAuthority4 reverses apac cargo journal after the broker amends the slip.
func IsApacCargoJournalWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacCargoJournalWithinLimit2 approves apac cargo journal before it reaches the ledger.
func IsApacCargoJournalWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindApacCargoJournalByLineCount returns every apac cargo journal matching the line count.
func (s *Store) FindApacCargoJournalByLineCount(ctx context.Context, lineCount int) ([]ApacCargoJournal, error) {
	const q = `SELECT journal_no, cargo_ref, voyage_ref, gross_weight_kg, lien_flag, deductible_amount
		FROM qnm.apac_cargo_journal WHERE line_count = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoJournalByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoJournal
	for rows.Next() {
		var r ApacCargoJournal
		if err := rows.Scan(&r.JournalNo, &r.CargoRef, &r.VoyageRef, &r.GrossWeightKg, &r.LienFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoJournalByGrossWeightKg returns every apac cargo journal matching the gross weight kg.
func (s *Store) FindApacCargoJournalByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ApacCargoJournal, error) {
	const q = `SELECT journal_no, cargo_ref, voyage_ref, gross_weight_kg, lien_flag, deductible_amount
		FROM qnm.apac_cargo_journal WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoJournalByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoJournal
	for rows.Next() {
		var r ApacCargoJournal
		if err := rows.Scan(&r.JournalNo, &r.CargoRef, &r.VoyageRef, &r.GrossWeightKg, &r.LienFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoJournalByLienFlag returns every apac cargo journal matching the lien flag.
func (s *Store) FindApacCargoJournalByLienFlag(ctx context.Context, lienFlag bool) ([]ApacCargoJournal, error) {
	const q = `SELECT journal_no, cargo_ref, voyage_ref, gross_weight_kg, lien_flag, deductible_amount
		FROM qnm.apac_cargo_journal WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoJournalByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoJournal
	for rows.Next() {
		var r ApacCargoJournal
		if err := rows.Scan(&r.JournalNo, &r.CargoRef, &r.VoyageRef, &r.GrossWeightKg, &r.LienFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoJournalByLineCount2 returns every apac cargo journal matching the line count.
func (s *Store) FindApacCargoJournalByLineCount2(ctx context.Context, lineCount int) ([]ApacCargoJournal, error) {
	const q = `SELECT journal_no, cargo_ref, voyage_ref, gross_weight_kg, lien_flag, deductible_amount
		FROM qnm.apac_cargo_journal WHERE line_count = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoJournalByLineCount2: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoJournal
	for rows.Next() {
		var r ApacCargoJournal
		if err := rows.Scan(&r.JournalNo, &r.CargoRef, &r.VoyageRef, &r.GrossWeightKg, &r.LienFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoJournalWithinAppetite4 reports on apac cargo journal after the broker amends the slip.
func IsApacCargoJournalWithinAppetite4(amount float64, ceiling float64) bool {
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

