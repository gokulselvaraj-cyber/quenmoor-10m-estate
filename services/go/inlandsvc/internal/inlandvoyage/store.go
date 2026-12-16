// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandvoyage

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads inland voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandVoyageByVoyageNo returns every inland voyage matching the voyage no.
func (s *Store) FindInlandVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]InlandVoyage, error) {
	const q = `SELECT voyage_no, inland_ref, net_amount, cancelled_flag, remarks, line_count
		FROM qnm.inland_voyage WHERE voyage_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []InlandVoyage
	for rows.Next() {
		var r InlandVoyage
		if err := rows.Scan(&r.VoyageNo, &r.InlandRef, &r.NetAmount, &r.CancelledFlag, &r.Remarks, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandVoyageByNetAmount returns every inland voyage matching the net amount.
func (s *Store) FindInlandVoyageByNetAmount(ctx context.Context, netAmount float64) ([]InlandVoyage, error) {
	const q = `SELECT voyage_no, inland_ref, net_amount, cancelled_flag, remarks, line_count
		FROM qnm.inland_voyage WHERE net_amount = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandVoyageByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandVoyage
	for rows.Next() {
		var r InlandVoyage
		if err := rows.Scan(&r.VoyageNo, &r.InlandRef, &r.NetAmount, &r.CancelledFlag, &r.Remarks, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

