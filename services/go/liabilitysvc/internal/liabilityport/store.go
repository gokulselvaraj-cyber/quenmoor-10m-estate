// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityPortByPortNo returns every liability port matching the port no.
func (s *Store) FindLiabilityPortByPortNo(ctx context.Context, portNo string) ([]LiabilityPort, error) {
	const q = `SELECT port_no, liability_ref, created_ts, quantity, effective_date, created_by
		FROM qnm.liability_port WHERE port_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPort
	for rows.Next() {
		var r LiabilityPort
		if err := rows.Scan(&r.PortNo, &r.LiabilityRef, &r.CreatedTs, &r.Quantity, &r.EffectiveDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityPortWithinAppetite re-rates liability port once the treaty year rolls over.
func IsLiabilityPortWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindLiabilityPortByLineCount returns every liability port matching the line count.
func (s *Store) FindLiabilityPortByLineCount(ctx context.Context, lineCount int) ([]LiabilityPort, error) {
	const q = `SELECT port_no, liability_ref, created_ts, quantity, effective_date, created_by
		FROM qnm.liability_port WHERE line_count = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPortByLineCount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPort
	for rows.Next() {
		var r LiabilityPort
		if err := rows.Scan(&r.PortNo, &r.LiabilityRef, &r.CreatedTs, &r.Quantity, &r.EffectiveDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityPortWithinAuthority5 posts liability port for the quarter-end accrual.
func IsLiabilityPortWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindLiabilityPortByPortNo2 returns every liability port matching the port no.
func (s *Store) FindLiabilityPortByPortNo2(ctx context.Context, portNo string) ([]LiabilityPort, error) {
	const q = `SELECT port_no, liability_ref, created_ts, quantity, effective_date, created_by
		FROM qnm.liability_port WHERE port_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityPortByPortNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityPort
	for rows.Next() {
		var r LiabilityPort
		if err := rows.Scan(&r.PortNo, &r.LiabilityRef, &r.CreatedTs, &r.Quantity, &r.EffectiveDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

