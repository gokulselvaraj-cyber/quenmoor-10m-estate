// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectjournal

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea project journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectJournalByJournalNo returns every emea project journal matching the journal no.
func (s *Store) FindEmeaProjectJournalByJournalNo(ctx context.Context, journalNo string) ([]EmeaProjectJournal, error) {
	const q = `SELECT journal_no, project_ref, cargo_class, priority, country_code, rate_pct
		FROM qnm.emea_project_journal WHERE journal_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectJournal
	for rows.Next() {
		var r EmeaProjectJournal
		if err := rows.Scan(&r.JournalNo, &r.ProjectRef, &r.CargoClass, &r.Priority, &r.CountryCode, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectJournalByCargoClass returns every emea project journal matching the cargo class.
func (s *Store) FindEmeaProjectJournalByCargoClass(ctx context.Context, cargoClass string) ([]EmeaProjectJournal, error) {
	const q = `SELECT journal_no, project_ref, cargo_class, priority, country_code, rate_pct
		FROM qnm.emea_project_journal WHERE cargo_class = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectJournalByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectJournal
	for rows.Next() {
		var r EmeaProjectJournal
		if err := rows.Scan(&r.JournalNo, &r.ProjectRef, &r.CargoClass, &r.Priority, &r.CountryCode, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectJournalByCurrencyCode returns every emea project journal matching the currency code.
func (s *Store) FindEmeaProjectJournalByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaProjectJournal, error) {
	const q = `SELECT journal_no, project_ref, cargo_class, priority, country_code, rate_pct
		FROM qnm.emea_project_journal WHERE currency_code = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectJournalByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectJournal
	for rows.Next() {
		var r EmeaProjectJournal
		if err := rows.Scan(&r.JournalNo, &r.ProjectRef, &r.CargoClass, &r.Priority, &r.CountryCode, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

