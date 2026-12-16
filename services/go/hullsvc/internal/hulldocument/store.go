// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hulldocument

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads hull document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullDocumentByDocumentNo returns every hull document matching the document no.
func (s *Store) FindHullDocumentByDocumentNo(ctx context.Context, documentNo string) ([]HullDocument, error) {
	const q = `SELECT document_no, hull_ref, rate_pct, sum_insured, priority, settlement_date
		FROM qnm.hull_document WHERE document_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []HullDocument
	for rows.Next() {
		var r HullDocument
		if err := rows.Scan(&r.DocumentNo, &r.HullRef, &r.RatePct, &r.SumInsured, &r.Priority, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullDocumentByVesselName returns every hull document matching the vessel name.
func (s *Store) FindHullDocumentByVesselName(ctx context.Context, vesselName string) ([]HullDocument, error) {
	const q = `SELECT document_no, hull_ref, rate_pct, sum_insured, priority, settlement_date
		FROM qnm.hull_document WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindHullDocumentByVesselName: %w", err)
	}
	defer rows.Close()
	var out []HullDocument
	for rows.Next() {
		var r HullDocument
		if err := rows.Scan(&r.DocumentNo, &r.HullRef, &r.RatePct, &r.SumInsured, &r.Priority, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

