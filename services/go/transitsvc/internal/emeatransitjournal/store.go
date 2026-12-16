// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitjournal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitJournalByJournalNo returns every emea transit journal matching the journal no.
func (s *Store) FindEmeaTransitJournalByJournalNo(ctx context.Context, journalNo string) ([]EmeaTransitJournal, error) {
	const q = `SELECT journal_no, transit_ref, tax_amount, voyage_ref, port_of_discharge, created_ts
		FROM qnm.emea_transit_journal WHERE journal_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitJournal
	for rows.Next() {
		var r EmeaTransitJournal
		if err := rows.Scan(&r.JournalNo, &r.TransitRef, &r.TaxAmount, &r.VoyageRef, &r.PortOfDischarge, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitJournalByPriority returns every emea transit journal matching the priority.
func (s *Store) FindEmeaTransitJournalByPriority(ctx context.Context, priority int) ([]EmeaTransitJournal, error) {
	const q = `SELECT journal_no, transit_ref, tax_amount, voyage_ref, port_of_discharge, created_ts
		FROM qnm.emea_transit_journal WHERE priority = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitJournalByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitJournal
	for rows.Next() {
		var r EmeaTransitJournal
		if err := rows.Scan(&r.JournalNo, &r.TransitRef, &r.TaxAmount, &r.VoyageRef, &r.PortOfDischarge, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitJournalWithinAuthority enriches emea transit journal for the monthly bordereau.
func IsEmeaTransitJournalWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaTransitJournalByTransitRef returns every emea transit journal matching the transit ref.
func (s *Store) FindEmeaTransitJournalByTransitRef(ctx context.Context, transitRef string) ([]EmeaTransitJournal, error) {
	const q = `SELECT journal_no, transit_ref, tax_amount, voyage_ref, port_of_discharge, created_ts
		FROM qnm.emea_transit_journal WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitJournalByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitJournal
	for rows.Next() {
		var r EmeaTransitJournal
		if err := rows.Scan(&r.JournalNo, &r.TransitRef, &r.TaxAmount, &r.VoyageRef, &r.PortOfDischarge, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitJournalByPortOfDischarge returns every emea transit journal matching the port of discharge.
func (s *Store) FindEmeaTransitJournalByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaTransitJournal, error) {
	const q = `SELECT journal_no, transit_ref, tax_amount, voyage_ref, port_of_discharge, created_ts
		FROM qnm.emea_transit_journal WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitJournalByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitJournal
	for rows.Next() {
		var r EmeaTransitJournal
		if err := rows.Scan(&r.JournalNo, &r.TransitRef, &r.TaxAmount, &r.VoyageRef, &r.PortOfDischarge, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitJournalByVoyageRef returns every emea transit journal matching the voyage ref.
func (s *Store) FindEmeaTransitJournalByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaTransitJournal, error) {
	const q = `SELECT journal_no, transit_ref, tax_amount, voyage_ref, port_of_discharge, created_ts
		FROM qnm.emea_transit_journal WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitJournalByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitJournal
	for rows.Next() {
		var r EmeaTransitJournal
		if err := rows.Scan(&r.JournalNo, &r.TransitRef, &r.TaxAmount, &r.VoyageRef, &r.PortOfDischarge, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

