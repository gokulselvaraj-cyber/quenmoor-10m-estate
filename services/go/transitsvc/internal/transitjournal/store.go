// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitjournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitJournalByJournalNo returns every transit journal matching the journal no.
func (s *Store) FindTransitJournalByJournalNo(ctx context.Context, journalNo string) ([]TransitJournal, error) {
	const q = `SELECT journal_no, transit_ref, settlement_date, insured_name, remarks, created_ts
		FROM qnm.transit_journal WHERE journal_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []TransitJournal
	for rows.Next() {
		var r TransitJournal
		if err := rows.Scan(&r.JournalNo, &r.TransitRef, &r.SettlementDate, &r.InsuredName, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitJournalByNetAmount returns every transit journal matching the net amount.
func (s *Store) FindTransitJournalByNetAmount(ctx context.Context, netAmount float64) ([]TransitJournal, error) {
	const q = `SELECT journal_no, transit_ref, settlement_date, insured_name, remarks, created_ts
		FROM qnm.transit_journal WHERE net_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitJournalByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitJournal
	for rows.Next() {
		var r TransitJournal
		if err := rows.Scan(&r.JournalNo, &r.TransitRef, &r.SettlementDate, &r.InsuredName, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitJournalWithinAuthority reconciles transit journal after the broker amends the slip.
func IsTransitJournalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitJournalWithinTolerance3 reports on transit journal for the monthly bordereau.
func IsTransitJournalWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindTransitJournalBySurveyorRef returns every transit journal matching the surveyor ref.
func (s *Store) FindTransitJournalBySurveyorRef(ctx context.Context, surveyorRef string) ([]TransitJournal, error) {
	const q = `SELECT journal_no, transit_ref, settlement_date, insured_name, remarks, created_ts
		FROM qnm.transit_journal WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitJournalBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []TransitJournal
	for rows.Next() {
		var r TransitJournal
		if err := rows.Scan(&r.JournalNo, &r.TransitRef, &r.SettlementDate, &r.InsuredName, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitJournalByCreatedTs returns every transit journal matching the created ts.
func (s *Store) FindTransitJournalByCreatedTs(ctx context.Context, createdTs time.Time) ([]TransitJournal, error) {
	const q = `SELECT journal_no, transit_ref, settlement_date, insured_name, remarks, created_ts
		FROM qnm.transit_journal WHERE created_ts = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindTransitJournalByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []TransitJournal
	for rows.Next() {
		var r TransitJournal
		if err := rows.Scan(&r.JournalNo, &r.TransitRef, &r.SettlementDate, &r.InsuredName, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitJournalByJournalNo2 returns every transit journal matching the journal no.
func (s *Store) FindTransitJournalByJournalNo2(ctx context.Context, journalNo string) ([]TransitJournal, error) {
	const q = `SELECT journal_no, transit_ref, settlement_date, insured_name, remarks, created_ts
		FROM qnm.transit_journal WHERE journal_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitJournalByJournalNo2: %w", err)
	}
	defer rows.Close()
	var out []TransitJournal
	for rows.Next() {
		var r TransitJournal
		if err := rows.Scan(&r.JournalNo, &r.TransitRef, &r.SettlementDate, &r.InsuredName, &r.Remarks, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitJournalWithinLimit2 screens transit journal when the surveyor report arrives.
func IsTransitJournalWithinLimit2(amount float64, ceiling float64) bool {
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

