// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargojournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoJournalByJournalNo returns every cargo journal matching the journal no.
func (s *Store) FindCargoJournalByJournalNo(ctx context.Context, journalNo string) ([]CargoJournal, error) {
	const q = `SELECT journal_no, cargo_ref, vessel_name, treaty_ref, cancelled_flag, cargo_class
		FROM qnm.cargo_journal WHERE journal_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []CargoJournal
	for rows.Next() {
		var r CargoJournal
		if err := rows.Scan(&r.JournalNo, &r.CargoRef, &r.VesselName, &r.TreatyRef, &r.CancelledFlag, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoJournalWithinTolerance2 reconciles cargo journal before it reaches the ledger.
func IsCargoJournalWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsCargoJournalWithinLimit5 reconciles cargo journal for the quarter-end accrual.
func IsCargoJournalWithinLimit5(amount float64, ceiling float64) bool {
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

