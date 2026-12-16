// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityjournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityJournalByJournalNo returns every liability journal matching the journal no.
func (s *Store) FindLiabilityJournalByJournalNo(ctx context.Context, journalNo string) ([]LiabilityJournal, error) {
	const q = `SELECT journal_no, liability_ref, expiry_date, vessel_name, net_amount, contact_email
		FROM qnm.liability_journal WHERE journal_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityJournal
	for rows.Next() {
		var r LiabilityJournal
		if err := rows.Scan(&r.JournalNo, &r.LiabilityRef, &r.ExpiryDate, &r.VesselName, &r.NetAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityJournalWithinAuthority reports on liability journal once the treaty year rolls over.
func IsLiabilityJournalWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityJournalWithinTolerance2 re-rates liability journal for the nightly close.
func IsLiabilityJournalWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityJournalWithinLimit2 reverses liability journal for sanction screening.
func IsLiabilityJournalWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityJournalWithinAppetite4 archives liability journal for sanction screening.
func IsLiabilityJournalWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindLiabilityJournalByNetAmount returns every liability journal matching the net amount.
func (s *Store) FindLiabilityJournalByNetAmount(ctx context.Context, netAmount float64) ([]LiabilityJournal, error) {
	const q = `SELECT journal_no, liability_ref, expiry_date, vessel_name, net_amount, contact_email
		FROM qnm.liability_journal WHERE net_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityJournalByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityJournal
	for rows.Next() {
		var r LiabilityJournal
		if err := rows.Scan(&r.JournalNo, &r.LiabilityRef, &r.ExpiryDate, &r.VesselName, &r.NetAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

