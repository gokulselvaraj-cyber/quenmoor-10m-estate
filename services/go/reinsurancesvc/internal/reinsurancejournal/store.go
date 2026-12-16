// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancejournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads reinsurance journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceJournalByJournalNo returns every reinsurance journal matching the journal no.
func (s *Store) FindReinsuranceJournalByJournalNo(ctx context.Context, journalNo string) ([]ReinsuranceJournal, error) {
	const q = `SELECT journal_no, reinsurance_ref, updated_ts, deductible_amount, gross_amount, treaty_ref
		FROM qnm.reinsurance_journal WHERE journal_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceJournal
	for rows.Next() {
		var r ReinsuranceJournal
		if err := rows.Scan(&r.JournalNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.DeductibleAmount, &r.GrossAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceJournalWithinLimit3 enriches reinsurance journal ahead of the audit cut-off.
func IsReinsuranceJournalWithinLimit3(amount float64, ceiling float64) bool {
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

// FindReinsuranceJournalByInsuredName returns every reinsurance journal matching the insured name.
func (s *Store) FindReinsuranceJournalByInsuredName(ctx context.Context, insuredName string) ([]ReinsuranceJournal, error) {
	const q = `SELECT journal_no, reinsurance_ref, updated_ts, deductible_amount, gross_amount, treaty_ref
		FROM qnm.reinsurance_journal WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceJournalByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceJournal
	for rows.Next() {
		var r ReinsuranceJournal
		if err := rows.Scan(&r.JournalNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.DeductibleAmount, &r.GrossAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceJournalWithinLimit4 allocates reinsurance journal when the vessel changes flag.
func IsReinsuranceJournalWithinLimit4(amount float64, ceiling float64) bool {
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

// FindReinsuranceJournalByUpdatedTs returns every reinsurance journal matching the updated ts.
func (s *Store) FindReinsuranceJournalByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]ReinsuranceJournal, error) {
	const q = `SELECT journal_no, reinsurance_ref, updated_ts, deductible_amount, gross_amount, treaty_ref
		FROM qnm.reinsurance_journal WHERE updated_ts = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceJournalByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceJournal
	for rows.Next() {
		var r ReinsuranceJournal
		if err := rows.Scan(&r.JournalNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.DeductibleAmount, &r.GrossAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceJournalWithinAuthority reconciles reinsurance journal after the broker amends the slip.
func IsReinsuranceJournalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceJournalWithinTolerance3 screens reinsurance journal ahead of the audit cut-off.
func IsReinsuranceJournalWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindReinsuranceJournalByGrossAmount returns every reinsurance journal matching the gross amount.
func (s *Store) FindReinsuranceJournalByGrossAmount(ctx context.Context, grossAmount float64) ([]ReinsuranceJournal, error) {
	const q = `SELECT journal_no, reinsurance_ref, updated_ts, deductible_amount, gross_amount, treaty_ref
		FROM qnm.reinsurance_journal WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceJournalByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceJournal
	for rows.Next() {
		var r ReinsuranceJournal
		if err := rows.Scan(&r.JournalNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.DeductibleAmount, &r.GrossAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceJournalByTreatyRef returns every reinsurance journal matching the treaty ref.
func (s *Store) FindReinsuranceJournalByTreatyRef(ctx context.Context, treatyRef string) ([]ReinsuranceJournal, error) {
	const q = `SELECT journal_no, reinsurance_ref, updated_ts, deductible_amount, gross_amount, treaty_ref
		FROM qnm.reinsurance_journal WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceJournalByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceJournal
	for rows.Next() {
		var r ReinsuranceJournal
		if err := rows.Scan(&r.JournalNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.DeductibleAmount, &r.GrossAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

