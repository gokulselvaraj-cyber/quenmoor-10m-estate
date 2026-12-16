// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullcancellation

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads hull cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullCancellationByCancellationNo returns every hull cancellation matching the cancellation no.
func (s *Store) FindHullCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]HullCancellation, error) {
	const q = `SELECT cancellation_no, hull_ref, contact_email, settlement_date, port_of_discharge, lien_flag
		FROM qnm.hull_cancellation WHERE cancellation_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []HullCancellation
	for rows.Next() {
		var r HullCancellation
		if err := rows.Scan(&r.CancellationNo, &r.HullRef, &r.ContactEmail, &r.SettlementDate, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullCancellationByCancellationNo2 returns every hull cancellation matching the cancellation no.
func (s *Store) FindHullCancellationByCancellationNo2(ctx context.Context, cancellationNo string) ([]HullCancellation, error) {
	const q = `SELECT cancellation_no, hull_ref, contact_email, settlement_date, port_of_discharge, lien_flag
		FROM qnm.hull_cancellation WHERE cancellation_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullCancellationByCancellationNo2: %w", err)
	}
	defer rows.Close()
	var out []HullCancellation
	for rows.Next() {
		var r HullCancellation
		if err := rows.Scan(&r.CancellationNo, &r.HullRef, &r.ContactEmail, &r.SettlementDate, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullCancellationByTreatyRef returns every hull cancellation matching the treaty ref.
func (s *Store) FindHullCancellationByTreatyRef(ctx context.Context, treatyRef string) ([]HullCancellation, error) {
	const q = `SELECT cancellation_no, hull_ref, contact_email, settlement_date, port_of_discharge, lien_flag
		FROM qnm.hull_cancellation WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullCancellationByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []HullCancellation
	for rows.Next() {
		var r HullCancellation
		if err := rows.Scan(&r.CancellationNo, &r.HullRef, &r.ContactEmail, &r.SettlementDate, &r.PortOfDischarge, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

