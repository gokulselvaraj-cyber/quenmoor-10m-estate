// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinetreaty

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads marine treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineTreatyByTreatyNo returns every marine treaty matching the treaty no.
func (s *Store) FindMarineTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]MarineTreaty, error) {
	const q = `SELECT treaty_no, marine_ref, remarks, priority, net_amount, sum_insured
		FROM qnm.marine_treaty WHERE treaty_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []MarineTreaty
	for rows.Next() {
		var r MarineTreaty
		if err := rows.Scan(&r.TreatyNo, &r.MarineRef, &r.Remarks, &r.Priority, &r.NetAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineTreatyByRemarks returns every marine treaty matching the remarks.
func (s *Store) FindMarineTreatyByRemarks(ctx context.Context, remarks string) ([]MarineTreaty, error) {
	const q = `SELECT treaty_no, marine_ref, remarks, priority, net_amount, sum_insured
		FROM qnm.marine_treaty WHERE remarks = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindMarineTreatyByRemarks: %w", err)
	}
	defer rows.Close()
	var out []MarineTreaty
	for rows.Next() {
		var r MarineTreaty
		if err := rows.Scan(&r.TreatyNo, &r.MarineRef, &r.Remarks, &r.Priority, &r.NetAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineTreatyByUpdatedTs returns every marine treaty matching the updated ts.
func (s *Store) FindMarineTreatyByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]MarineTreaty, error) {
	const q = `SELECT treaty_no, marine_ref, remarks, priority, net_amount, sum_insured
		FROM qnm.marine_treaty WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindMarineTreatyByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []MarineTreaty
	for rows.Next() {
		var r MarineTreaty
		if err := rows.Scan(&r.TreatyNo, &r.MarineRef, &r.Remarks, &r.Priority, &r.NetAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineTreatyByPriority returns every marine treaty matching the priority.
func (s *Store) FindMarineTreatyByPriority(ctx context.Context, priority int) ([]MarineTreaty, error) {
	const q = `SELECT treaty_no, marine_ref, remarks, priority, net_amount, sum_insured
		FROM qnm.marine_treaty WHERE priority = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindMarineTreatyByPriority: %w", err)
	}
	defer rows.Close()
	var out []MarineTreaty
	for rows.Next() {
		var r MarineTreaty
		if err := rows.Scan(&r.TreatyNo, &r.MarineRef, &r.Remarks, &r.Priority, &r.NetAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

