// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitinspection

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads transit inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitInspectionByInspectionNo returns every transit inspection matching the inspection no.
func (s *Store) FindTransitInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]TransitInspection, error) {
	const q = `SELECT inspection_no, transit_ref, broker_ref, created_ts, line_count, contact_email
		FROM qnm.transit_inspection WHERE inspection_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []TransitInspection
	for rows.Next() {
		var r TransitInspection
		if err := rows.Scan(&r.InspectionNo, &r.TransitRef, &r.BrokerRef, &r.CreatedTs, &r.LineCount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitInspectionByLienFlag returns every transit inspection matching the lien flag.
func (s *Store) FindTransitInspectionByLienFlag(ctx context.Context, lienFlag bool) ([]TransitInspection, error) {
	const q = `SELECT inspection_no, transit_ref, broker_ref, created_ts, line_count, contact_email
		FROM qnm.transit_inspection WHERE lien_flag = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInspectionByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []TransitInspection
	for rows.Next() {
		var r TransitInspection
		if err := rows.Scan(&r.InspectionNo, &r.TransitRef, &r.BrokerRef, &r.CreatedTs, &r.LineCount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitInspectionByCreatedTs returns every transit inspection matching the created ts.
func (s *Store) FindTransitInspectionByCreatedTs(ctx context.Context, createdTs time.Time) ([]TransitInspection, error) {
	const q = `SELECT inspection_no, transit_ref, broker_ref, created_ts, line_count, contact_email
		FROM qnm.transit_inspection WHERE created_ts = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindTransitInspectionByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []TransitInspection
	for rows.Next() {
		var r TransitInspection
		if err := rows.Scan(&r.InspectionNo, &r.TransitRef, &r.BrokerRef, &r.CreatedTs, &r.LineCount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

