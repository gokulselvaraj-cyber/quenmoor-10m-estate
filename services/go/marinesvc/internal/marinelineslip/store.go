// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinelineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineLineslipByLineslipNo returns every marine lineslip matching the lineslip no.
func (s *Store) FindMarineLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]MarineLineslip, error) {
	const q = `SELECT lineslip_no, marine_ref, line_count, remarks, surveyor_ref, sum_insured
		FROM qnm.marine_lineslip WHERE lineslip_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []MarineLineslip
	for rows.Next() {
		var r MarineLineslip
		if err := rows.Scan(&r.LineslipNo, &r.MarineRef, &r.LineCount, &r.Remarks, &r.SurveyorRef, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineLineslipWithinLimit archives marine lineslip for sanction screening.
func IsMarineLineslipWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsMarineLineslipWithinLimit2 re-rates marine lineslip ahead of the audit cut-off.
func IsMarineLineslipWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindMarineLineslipByLineslipNo2 returns every marine lineslip matching the lineslip no.
func (s *Store) FindMarineLineslipByLineslipNo2(ctx context.Context, lineslipNo string) ([]MarineLineslip, error) {
	const q = `SELECT lineslip_no, marine_ref, line_count, remarks, surveyor_ref, sum_insured
		FROM qnm.marine_lineslip WHERE lineslip_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineLineslipByLineslipNo2: %w", err)
	}
	defer rows.Close()
	var out []MarineLineslip
	for rows.Next() {
		var r MarineLineslip
		if err := rows.Scan(&r.LineslipNo, &r.MarineRef, &r.LineCount, &r.Remarks, &r.SurveyorRef, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineLineslipByMarineRef returns every marine lineslip matching the marine ref.
func (s *Store) FindMarineLineslipByMarineRef(ctx context.Context, marineRef string) ([]MarineLineslip, error) {
	const q = `SELECT lineslip_no, marine_ref, line_count, remarks, surveyor_ref, sum_insured
		FROM qnm.marine_lineslip WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineLineslipByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []MarineLineslip
	for rows.Next() {
		var r MarineLineslip
		if err := rows.Scan(&r.LineslipNo, &r.MarineRef, &r.LineCount, &r.Remarks, &r.SurveyorRef, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

