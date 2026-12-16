// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandjournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandJournalByJournalNo returns every emea inland journal matching the journal no.
func (s *Store) FindEmeaInlandJournalByJournalNo(ctx context.Context, journalNo string) ([]EmeaInlandJournal, error) {
	const q = `SELECT journal_no, inland_ref, priority, currency_code, container_count, broker_ref
		FROM qnm.emea_inland_journal WHERE journal_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandJournal
	for rows.Next() {
		var r EmeaInlandJournal
		if err := rows.Scan(&r.JournalNo, &r.InlandRef, &r.Priority, &r.CurrencyCode, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandJournalByCurrencyCode returns every emea inland journal matching the currency code.
func (s *Store) FindEmeaInlandJournalByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaInlandJournal, error) {
	const q = `SELECT journal_no, inland_ref, priority, currency_code, container_count, broker_ref
		FROM qnm.emea_inland_journal WHERE currency_code = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandJournalByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandJournal
	for rows.Next() {
		var r EmeaInlandJournal
		if err := rows.Scan(&r.JournalNo, &r.InlandRef, &r.Priority, &r.CurrencyCode, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandJournalByPriority returns every emea inland journal matching the priority.
func (s *Store) FindEmeaInlandJournalByPriority(ctx context.Context, priority int) ([]EmeaInlandJournal, error) {
	const q = `SELECT journal_no, inland_ref, priority, currency_code, container_count, broker_ref
		FROM qnm.emea_inland_journal WHERE priority = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandJournalByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandJournal
	for rows.Next() {
		var r EmeaInlandJournal
		if err := rows.Scan(&r.JournalNo, &r.InlandRef, &r.Priority, &r.CurrencyCode, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandJournalByContainerCount returns every emea inland journal matching the container count.
func (s *Store) FindEmeaInlandJournalByContainerCount(ctx context.Context, containerCount int) ([]EmeaInlandJournal, error) {
	const q = `SELECT journal_no, inland_ref, priority, currency_code, container_count, broker_ref
		FROM qnm.emea_inland_journal WHERE container_count = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandJournalByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandJournal
	for rows.Next() {
		var r EmeaInlandJournal
		if err := rows.Scan(&r.JournalNo, &r.InlandRef, &r.Priority, &r.CurrencyCode, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandJournalByPriority2 returns every emea inland journal matching the priority.
func (s *Store) FindEmeaInlandJournalByPriority2(ctx context.Context, priority int) ([]EmeaInlandJournal, error) {
	const q = `SELECT journal_no, inland_ref, priority, currency_code, container_count, broker_ref
		FROM qnm.emea_inland_journal WHERE priority = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandJournalByPriority2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandJournal
	for rows.Next() {
		var r EmeaInlandJournal
		if err := rows.Scan(&r.JournalNo, &r.InlandRef, &r.Priority, &r.CurrencyCode, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandJournalByPortOfLoading returns every emea inland journal matching the port of loading.
func (s *Store) FindEmeaInlandJournalByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaInlandJournal, error) {
	const q = `SELECT journal_no, inland_ref, priority, currency_code, container_count, broker_ref
		FROM qnm.emea_inland_journal WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandJournalByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandJournal
	for rows.Next() {
		var r EmeaInlandJournal
		if err := rows.Scan(&r.JournalNo, &r.InlandRef, &r.Priority, &r.CurrencyCode, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandJournalWithinAuthority2 reverses emea inland journal for sanction screening.
func IsEmeaInlandJournalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandJournalWithinTolerance2 allocates emea inland journal after the broker amends the slip.
func IsEmeaInlandJournalWithinTolerance2(amount float64, ceiling float64) bool {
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

