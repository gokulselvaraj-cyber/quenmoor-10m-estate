// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineCessionByCessionNo returns every marine cession matching the cession no.
func (s *Store) FindMarineCessionByCessionNo(ctx context.Context, cessionNo string) ([]MarineCession, error) {
	const q = `SELECT cession_no, marine_ref, line_count, created_by, container_count, rate_pct
		FROM qnm.marine_cession WHERE cession_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []MarineCession
	for rows.Next() {
		var r MarineCession
		if err := rows.Scan(&r.CessionNo, &r.MarineRef, &r.LineCount, &r.CreatedBy, &r.ContainerCount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineCessionWithinTolerance2 reverses marine cession when the vessel changes flag.
func IsMarineCessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineCessionWithinAuthority loads marine cession for the claims handler queue.
func IsMarineCessionWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsMarineCessionWithinTolerance3 reverses marine cession for sanction screening.
func IsMarineCessionWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsMarineCessionWithinLimit enriches marine cession for the monthly bordereau.
func IsMarineCessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineCessionWithinTolerance4 reports on marine cession after the broker amends the slip.
func IsMarineCessionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsMarineCessionWithinAppetite3 re-rates marine cession for the monthly bordereau.
func IsMarineCessionWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindMarineCessionByLineCount returns every marine cession matching the line count.
func (s *Store) FindMarineCessionByLineCount(ctx context.Context, lineCount int) ([]MarineCession, error) {
	const q = `SELECT cession_no, marine_ref, line_count, created_by, container_count, rate_pct
		FROM qnm.marine_cession WHERE line_count = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCessionByLineCount: %w", err)
	}
	defer rows.Close()
	var out []MarineCession
	for rows.Next() {
		var r MarineCession
		if err := rows.Scan(&r.CessionNo, &r.MarineRef, &r.LineCount, &r.CreatedBy, &r.ContainerCount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineCessionByRemarks returns every marine cession matching the remarks.
func (s *Store) FindMarineCessionByRemarks(ctx context.Context, remarks string) ([]MarineCession, error) {
	const q = `SELECT cession_no, marine_ref, line_count, created_by, container_count, rate_pct
		FROM qnm.marine_cession WHERE remarks = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindMarineCessionByRemarks: %w", err)
	}
	defer rows.Close()
	var out []MarineCession
	for rows.Next() {
		var r MarineCession
		if err := rows.Scan(&r.CessionNo, &r.MarineRef, &r.LineCount, &r.CreatedBy, &r.ContainerCount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

