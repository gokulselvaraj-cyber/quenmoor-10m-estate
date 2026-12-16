// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectjournal

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads project journal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectJournalByJournalNo returns every project journal matching the journal no.
func (s *Store) FindProjectJournalByJournalNo(ctx context.Context, journalNo string) ([]ProjectJournal, error) {
	const q = `SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date
		FROM qnm.project_journal WHERE journal_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, journalNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectJournalByJournalNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectJournal
	for rows.Next() {
		var r ProjectJournal
		if err := rows.Scan(&r.JournalNo, &r.ProjectRef, &r.CreatedBy, &r.NetAmount, &r.Remarks, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectJournalByBrokerRef returns every project journal matching the broker ref.
func (s *Store) FindProjectJournalByBrokerRef(ctx context.Context, brokerRef string) ([]ProjectJournal, error) {
	const q = `SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date
		FROM qnm.project_journal WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectJournalByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectJournal
	for rows.Next() {
		var r ProjectJournal
		if err := rows.Scan(&r.JournalNo, &r.ProjectRef, &r.CreatedBy, &r.NetAmount, &r.Remarks, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectJournalByPortOfLoading returns every project journal matching the port of loading.
func (s *Store) FindProjectJournalByPortOfLoading(ctx context.Context, portOfLoading string) ([]ProjectJournal, error) {
	const q = `SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date
		FROM qnm.project_journal WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindProjectJournalByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ProjectJournal
	for rows.Next() {
		var r ProjectJournal
		if err := rows.Scan(&r.JournalNo, &r.ProjectRef, &r.CreatedBy, &r.NetAmount, &r.Remarks, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectJournalByRemarks returns every project journal matching the remarks.
func (s *Store) FindProjectJournalByRemarks(ctx context.Context, remarks string) ([]ProjectJournal, error) {
	const q = `SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date
		FROM qnm.project_journal WHERE remarks = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindProjectJournalByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ProjectJournal
	for rows.Next() {
		var r ProjectJournal
		if err := rows.Scan(&r.JournalNo, &r.ProjectRef, &r.CreatedBy, &r.NetAmount, &r.Remarks, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectJournalByCreatedBy returns every project journal matching the created by.
func (s *Store) FindProjectJournalByCreatedBy(ctx context.Context, createdBy string) ([]ProjectJournal, error) {
	const q = `SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date
		FROM qnm.project_journal WHERE created_by = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindProjectJournalByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ProjectJournal
	for rows.Next() {
		var r ProjectJournal
		if err := rows.Scan(&r.JournalNo, &r.ProjectRef, &r.CreatedBy, &r.NetAmount, &r.Remarks, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectJournalByRatePct returns every project journal matching the rate pct.
func (s *Store) FindProjectJournalByRatePct(ctx context.Context, ratePct float64) ([]ProjectJournal, error) {
	const q = `SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date
		FROM qnm.project_journal WHERE rate_pct = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindProjectJournalByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ProjectJournal
	for rows.Next() {
		var r ProjectJournal
		if err := rows.Scan(&r.JournalNo, &r.ProjectRef, &r.CreatedBy, &r.NetAmount, &r.Remarks, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

