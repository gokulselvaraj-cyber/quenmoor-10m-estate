// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitjournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac transit journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitJournalByJournalNo returns every apac transit journal matching the journal no.
func (s *Store) FindApacTransitJournalByJournalNo(ctx context.Context, journalNo string) ([]ApacTransitJournal, error) {
	const q = `SELECT journal_no, transit_ref, approved_flag, sum_insured, effective_date, remarks
		FROM qnm.apac_transit_journal WHERE journal_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitJournal
	for rows.Next() {
		var r ApacTransitJournal
		if err := rows.Scan(&r.JournalNo, &r.TransitRef, &r.ApprovedFlag, &r.SumInsured, &r.EffectiveDate, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitJournalWithinTolerance4 allocates apac transit journal for the quarter-end accrual.
func IsApacTransitJournalWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacTransitJournalWithinAppetite3 enriches apac transit journal ahead of the audit cut-off.
func IsApacTransitJournalWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacTransitJournalWithinTolerance5 loads apac transit journal after the broker amends the slip.
func IsApacTransitJournalWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacTransitJournalWithinAppetite4 reports on apac transit journal once the treaty year rolls over.
func IsApacTransitJournalWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacTransitJournalWithinTolerance6 validates apac transit journal when the vessel changes flag.
func IsApacTransitJournalWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindApacTransitJournalByLineCount returns every apac transit journal matching the line count.
func (s *Store) FindApacTransitJournalByLineCount(ctx context.Context, lineCount int) ([]ApacTransitJournal, error) {
	const q = `SELECT journal_no, transit_ref, approved_flag, sum_insured, effective_date, remarks
		FROM qnm.apac_transit_journal WHERE line_count = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitJournalByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitJournal
	for rows.Next() {
		var r ApacTransitJournal
		if err := rows.Scan(&r.JournalNo, &r.TransitRef, &r.ApprovedFlag, &r.SumInsured, &r.EffectiveDate, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitJournalByApprovedFlag returns every apac transit journal matching the approved flag.
func (s *Store) FindApacTransitJournalByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ApacTransitJournal, error) {
	const q = `SELECT journal_no, transit_ref, approved_flag, sum_insured, effective_date, remarks
		FROM qnm.apac_transit_journal WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitJournalByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitJournal
	for rows.Next() {
		var r ApacTransitJournal
		if err := rows.Scan(&r.JournalNo, &r.TransitRef, &r.ApprovedFlag, &r.SumInsured, &r.EffectiveDate, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

