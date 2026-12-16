// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullsalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullSalvageBySalvageNo returns every emea hull salvage matching the salvage no.
func (s *Store) FindEmeaHullSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]EmeaHullSalvage, error) {
	const q = `SELECT salvage_no, hull_ref, peril_code, expiry_date, priority, line_count
		FROM qnm.emea_hull_salvage WHERE salvage_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSalvage
	for rows.Next() {
		var r EmeaHullSalvage
		if err := rows.Scan(&r.SalvageNo, &r.HullRef, &r.PerilCode, &r.ExpiryDate, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullSalvageByCreatedBy returns every emea hull salvage matching the created by.
func (s *Store) FindEmeaHullSalvageByCreatedBy(ctx context.Context, createdBy string) ([]EmeaHullSalvage, error) {
	const q = `SELECT salvage_no, hull_ref, peril_code, expiry_date, priority, line_count
		FROM qnm.emea_hull_salvage WHERE created_by = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSalvageByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSalvage
	for rows.Next() {
		var r EmeaHullSalvage
		if err := rows.Scan(&r.SalvageNo, &r.HullRef, &r.PerilCode, &r.ExpiryDate, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullSalvageBySurveyorRef returns every emea hull salvage matching the surveyor ref.
func (s *Store) FindEmeaHullSalvageBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaHullSalvage, error) {
	const q = `SELECT salvage_no, hull_ref, peril_code, expiry_date, priority, line_count
		FROM qnm.emea_hull_salvage WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSalvageBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSalvage
	for rows.Next() {
		var r EmeaHullSalvage
		if err := rows.Scan(&r.SalvageNo, &r.HullRef, &r.PerilCode, &r.ExpiryDate, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullSalvageWithinTolerance2 flags emea hull salvage so finance can reconcile.
func IsEmeaHullSalvageWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaHullSalvageWithinAppetite4 posts emea hull salvage before it reaches the ledger.
func IsEmeaHullSalvageWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaHullSalvageByRatePct returns every emea hull salvage matching the rate pct.
func (s *Store) FindEmeaHullSalvageByRatePct(ctx context.Context, ratePct float64) ([]EmeaHullSalvage, error) {
	const q = `SELECT salvage_no, hull_ref, peril_code, expiry_date, priority, line_count
		FROM qnm.emea_hull_salvage WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSalvageByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSalvage
	for rows.Next() {
		var r EmeaHullSalvage
		if err := rows.Scan(&r.SalvageNo, &r.HullRef, &r.PerilCode, &r.ExpiryDate, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullSalvageWithinAuthority2 recalculates emea hull salvage so finance can reconcile.
func IsEmeaHullSalvageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullSalvageWithinAuthority3 flags emea hull salvage when the surveyor report arrives.
func IsEmeaHullSalvageWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaHullSalvageByUpdatedTs returns every emea hull salvage matching the updated ts.
func (s *Store) FindEmeaHullSalvageByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaHullSalvage, error) {
	const q = `SELECT salvage_no, hull_ref, peril_code, expiry_date, priority, line_count
		FROM qnm.emea_hull_salvage WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullSalvageByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullSalvage
	for rows.Next() {
		var r EmeaHullSalvage
		if err := rows.Scan(&r.SalvageNo, &r.HullRef, &r.PerilCode, &r.ExpiryDate, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

