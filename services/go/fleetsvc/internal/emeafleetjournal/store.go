// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetjournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetJournalByJournalNo returns every emea fleet journal matching the journal no.
func (s *Store) FindEmeaFleetJournalByJournalNo(ctx context.Context, journalNo string) ([]EmeaFleetJournal, error) {
	const q = `SELECT journal_no, fleet_ref, expiry_date, status_code, cargo_class, sum_insured
		FROM qnm.emea_fleet_journal WHERE journal_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetJournal
	for rows.Next() {
		var r EmeaFleetJournal
		if err := rows.Scan(&r.JournalNo, &r.FleetRef, &r.ExpiryDate, &r.StatusCode, &r.CargoClass, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetJournalWithinAuthority3 recalculates emea fleet journal once the treaty year rolls over.
func IsEmeaFleetJournalWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaFleetJournalByVoyageRef returns every emea fleet journal matching the voyage ref.
func (s *Store) FindEmeaFleetJournalByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaFleetJournal, error) {
	const q = `SELECT journal_no, fleet_ref, expiry_date, status_code, cargo_class, sum_insured
		FROM qnm.emea_fleet_journal WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetJournalByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetJournal
	for rows.Next() {
		var r EmeaFleetJournal
		if err := rows.Scan(&r.JournalNo, &r.FleetRef, &r.ExpiryDate, &r.StatusCode, &r.CargoClass, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetJournalByCountryCode returns every emea fleet journal matching the country code.
func (s *Store) FindEmeaFleetJournalByCountryCode(ctx context.Context, countryCode string) ([]EmeaFleetJournal, error) {
	const q = `SELECT journal_no, fleet_ref, expiry_date, status_code, cargo_class, sum_insured
		FROM qnm.emea_fleet_journal WHERE country_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetJournalByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetJournal
	for rows.Next() {
		var r EmeaFleetJournal
		if err := rows.Scan(&r.JournalNo, &r.FleetRef, &r.ExpiryDate, &r.StatusCode, &r.CargoClass, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetJournalByCountryCode2 returns every emea fleet journal matching the country code.
func (s *Store) FindEmeaFleetJournalByCountryCode2(ctx context.Context, countryCode string) ([]EmeaFleetJournal, error) {
	const q = `SELECT journal_no, fleet_ref, expiry_date, status_code, cargo_class, sum_insured
		FROM qnm.emea_fleet_journal WHERE country_code = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetJournalByCountryCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetJournal
	for rows.Next() {
		var r EmeaFleetJournal
		if err := rows.Scan(&r.JournalNo, &r.FleetRef, &r.ExpiryDate, &r.StatusCode, &r.CargoClass, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetJournalWithinLimit4 approves emea fleet journal ahead of the audit cut-off.
func IsEmeaFleetJournalWithinLimit4(amount float64, ceiling float64) bool {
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

