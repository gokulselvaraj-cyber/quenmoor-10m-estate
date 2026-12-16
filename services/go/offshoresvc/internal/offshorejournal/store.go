// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorejournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads offshore journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreJournalByJournalNo returns every offshore journal matching the journal no.
func (s *Store) FindOffshoreJournalByJournalNo(ctx context.Context, journalNo string) ([]OffshoreJournal, error) {
	const q = `SELECT journal_no, offshore_ref, rate_pct, deductible_amount, expiry_date, container_count
		FROM qnm.offshore_journal WHERE journal_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreJournal
	for rows.Next() {
		var r OffshoreJournal
		if err := rows.Scan(&r.JournalNo, &r.OffshoreRef, &r.RatePct, &r.DeductibleAmount, &r.ExpiryDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreJournalWithinLimit6 posts offshore journal ahead of the audit cut-off.
func IsOffshoreJournalWithinLimit6(amount float64, ceiling float64) bool {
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

// FindOffshoreJournalByEffectiveDate returns every offshore journal matching the effective date.
func (s *Store) FindOffshoreJournalByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]OffshoreJournal, error) {
	const q = `SELECT journal_no, offshore_ref, rate_pct, deductible_amount, expiry_date, container_count
		FROM qnm.offshore_journal WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreJournalByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []OffshoreJournal
	for rows.Next() {
		var r OffshoreJournal
		if err := rows.Scan(&r.JournalNo, &r.OffshoreRef, &r.RatePct, &r.DeductibleAmount, &r.ExpiryDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreJournalByContainerCount returns every offshore journal matching the container count.
func (s *Store) FindOffshoreJournalByContainerCount(ctx context.Context, containerCount int) ([]OffshoreJournal, error) {
	const q = `SELECT journal_no, offshore_ref, rate_pct, deductible_amount, expiry_date, container_count
		FROM qnm.offshore_journal WHERE container_count = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreJournalByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreJournal
	for rows.Next() {
		var r OffshoreJournal
		if err := rows.Scan(&r.JournalNo, &r.OffshoreRef, &r.RatePct, &r.DeductibleAmount, &r.ExpiryDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreJournalByJournalNo2 returns every offshore journal matching the journal no.
func (s *Store) FindOffshoreJournalByJournalNo2(ctx context.Context, journalNo string) ([]OffshoreJournal, error) {
	const q = `SELECT journal_no, offshore_ref, rate_pct, deductible_amount, expiry_date, container_count
		FROM qnm.offshore_journal WHERE journal_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreJournalByJournalNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreJournal
	for rows.Next() {
		var r OffshoreJournal
		if err := rows.Scan(&r.JournalNo, &r.OffshoreRef, &r.RatePct, &r.DeductibleAmount, &r.ExpiryDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreJournalByQuantity returns every offshore journal matching the quantity.
func (s *Store) FindOffshoreJournalByQuantity(ctx context.Context, quantity int) ([]OffshoreJournal, error) {
	const q = `SELECT journal_no, offshore_ref, rate_pct, deductible_amount, expiry_date, container_count
		FROM qnm.offshore_journal WHERE quantity = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreJournalByQuantity: %w", err)
	}
	defer rows.Close()
	var out []OffshoreJournal
	for rows.Next() {
		var r OffshoreJournal
		if err := rows.Scan(&r.JournalNo, &r.OffshoreRef, &r.RatePct, &r.DeductibleAmount, &r.ExpiryDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreJournalByQuantity2 returns every offshore journal matching the quantity.
func (s *Store) FindOffshoreJournalByQuantity2(ctx context.Context, quantity int) ([]OffshoreJournal, error) {
	const q = `SELECT journal_no, offshore_ref, rate_pct, deductible_amount, expiry_date, container_count
		FROM qnm.offshore_journal WHERE quantity = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreJournalByQuantity2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreJournal
	for rows.Next() {
		var r OffshoreJournal
		if err := rows.Scan(&r.JournalNo, &r.OffshoreRef, &r.RatePct, &r.DeductibleAmount, &r.ExpiryDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreJournalByContainerCount2 returns every offshore journal matching the container count.
func (s *Store) FindOffshoreJournalByContainerCount2(ctx context.Context, containerCount int) ([]OffshoreJournal, error) {
	const q = `SELECT journal_no, offshore_ref, rate_pct, deductible_amount, expiry_date, container_count
		FROM qnm.offshore_journal WHERE container_count = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreJournalByContainerCount2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreJournal
	for rows.Next() {
		var r OffshoreJournal
		if err := rows.Scan(&r.JournalNo, &r.OffshoreRef, &r.RatePct, &r.DeductibleAmount, &r.ExpiryDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

