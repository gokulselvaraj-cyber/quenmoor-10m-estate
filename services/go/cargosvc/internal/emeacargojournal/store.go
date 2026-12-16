// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargojournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoJournalByJournalNo returns every emea cargo journal matching the journal no.
func (s *Store) FindEmeaCargoJournalByJournalNo(ctx context.Context, journalNo string) ([]EmeaCargoJournal, error) {
	const q = `SELECT journal_no, cargo_ref, reserve_amount, priority, lien_flag, expiry_date
		FROM qnm.emea_cargo_journal WHERE journal_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoJournal
	for rows.Next() {
		var r EmeaCargoJournal
		if err := rows.Scan(&r.JournalNo, &r.CargoRef, &r.ReserveAmount, &r.Priority, &r.LienFlag, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoJournalWithinTolerance2 reverses emea cargo journal when the vessel changes flag.
func IsEmeaCargoJournalWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoJournalByPriority returns every emea cargo journal matching the priority.
func (s *Store) FindEmeaCargoJournalByPriority(ctx context.Context, priority int) ([]EmeaCargoJournal, error) {
	const q = `SELECT journal_no, cargo_ref, reserve_amount, priority, lien_flag, expiry_date
		FROM qnm.emea_cargo_journal WHERE priority = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoJournalByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoJournal
	for rows.Next() {
		var r EmeaCargoJournal
		if err := rows.Scan(&r.JournalNo, &r.CargoRef, &r.ReserveAmount, &r.Priority, &r.LienFlag, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoJournalWithinTolerance3 screens emea cargo journal when the vessel changes flag.
func IsEmeaCargoJournalWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaCargoJournalWithinAuthority2 recalculates emea cargo journal for the claims handler queue.
func IsEmeaCargoJournalWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaCargoJournalByPortOfLoading returns every emea cargo journal matching the port of loading.
func (s *Store) FindEmeaCargoJournalByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaCargoJournal, error) {
	const q = `SELECT journal_no, cargo_ref, reserve_amount, priority, lien_flag, expiry_date
		FROM qnm.emea_cargo_journal WHERE port_of_loading = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoJournalByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoJournal
	for rows.Next() {
		var r EmeaCargoJournal
		if err := rows.Scan(&r.JournalNo, &r.CargoRef, &r.ReserveAmount, &r.Priority, &r.LienFlag, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoJournalByLienFlag returns every emea cargo journal matching the lien flag.
func (s *Store) FindEmeaCargoJournalByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaCargoJournal, error) {
	const q = `SELECT journal_no, cargo_ref, reserve_amount, priority, lien_flag, expiry_date
		FROM qnm.emea_cargo_journal WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoJournalByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoJournal
	for rows.Next() {
		var r EmeaCargoJournal
		if err := rows.Scan(&r.JournalNo, &r.CargoRef, &r.ReserveAmount, &r.Priority, &r.LienFlag, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

