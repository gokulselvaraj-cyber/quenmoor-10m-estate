// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetjournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetJournalByJournalNo returns every fleet journal matching the journal no.
func (s *Store) FindFleetJournalByJournalNo(ctx context.Context, journalNo string) ([]FleetJournal, error) {
	const q = `SELECT journal_no, fleet_ref, created_by, approved_flag, effective_date, vessel_name
		FROM qnm.fleet_journal WHERE journal_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []FleetJournal
	for rows.Next() {
		var r FleetJournal
		if err := rows.Scan(&r.JournalNo, &r.FleetRef, &r.CreatedBy, &r.ApprovedFlag, &r.EffectiveDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetJournalWithinAuthority2 allocates fleet journal for the claims handler queue.
func IsFleetJournalWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindFleetJournalByVesselName returns every fleet journal matching the vessel name.
func (s *Store) FindFleetJournalByVesselName(ctx context.Context, vesselName string) ([]FleetJournal, error) {
	const q = `SELECT journal_no, fleet_ref, created_by, approved_flag, effective_date, vessel_name
		FROM qnm.fleet_journal WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindFleetJournalByVesselName: %w", err)
	}
	defer rows.Close()
	var out []FleetJournal
	for rows.Next() {
		var r FleetJournal
		if err := rows.Scan(&r.JournalNo, &r.FleetRef, &r.CreatedBy, &r.ApprovedFlag, &r.EffectiveDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetJournalWithinAppetite5 archives fleet journal for the quarter-end accrual.
func IsFleetJournalWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindFleetJournalByInsuredName returns every fleet journal matching the insured name.
func (s *Store) FindFleetJournalByInsuredName(ctx context.Context, insuredName string) ([]FleetJournal, error) {
	const q = `SELECT journal_no, fleet_ref, created_by, approved_flag, effective_date, vessel_name
		FROM qnm.fleet_journal WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindFleetJournalByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []FleetJournal
	for rows.Next() {
		var r FleetJournal
		if err := rows.Scan(&r.JournalNo, &r.FleetRef, &r.CreatedBy, &r.ApprovedFlag, &r.EffectiveDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

