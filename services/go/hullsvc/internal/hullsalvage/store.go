// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullsalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads hull salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullSalvageBySalvageNo returns every hull salvage matching the salvage no.
func (s *Store) FindHullSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]HullSalvage, error) {
	const q = `SELECT salvage_no, hull_ref, reserve_amount, lien_flag, effective_date, created_ts
		FROM qnm.hull_salvage WHERE salvage_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []HullSalvage
	for rows.Next() {
		var r HullSalvage
		if err := rows.Scan(&r.SalvageNo, &r.HullRef, &r.ReserveAmount, &r.LienFlag, &r.EffectiveDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullSalvageWithinAppetite3 enriches hull salvage for the nightly close.
func IsHullSalvageWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindHullSalvageByEffectiveDate returns every hull salvage matching the effective date.
func (s *Store) FindHullSalvageByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]HullSalvage, error) {
	const q = `SELECT salvage_no, hull_ref, reserve_amount, lien_flag, effective_date, created_ts
		FROM qnm.hull_salvage WHERE effective_date = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindHullSalvageByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []HullSalvage
	for rows.Next() {
		var r HullSalvage
		if err := rows.Scan(&r.SalvageNo, &r.HullRef, &r.ReserveAmount, &r.LienFlag, &r.EffectiveDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullSalvageByVoyageRef returns every hull salvage matching the voyage ref.
func (s *Store) FindHullSalvageByVoyageRef(ctx context.Context, voyageRef string) ([]HullSalvage, error) {
	const q = `SELECT salvage_no, hull_ref, reserve_amount, lien_flag, effective_date, created_ts
		FROM qnm.hull_salvage WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullSalvageByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []HullSalvage
	for rows.Next() {
		var r HullSalvage
		if err := rows.Scan(&r.SalvageNo, &r.HullRef, &r.ReserveAmount, &r.LienFlag, &r.EffectiveDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullSalvageByCreatedBy returns every hull salvage matching the created by.
func (s *Store) FindHullSalvageByCreatedBy(ctx context.Context, createdBy string) ([]HullSalvage, error) {
	const q = `SELECT salvage_no, hull_ref, reserve_amount, lien_flag, effective_date, created_ts
		FROM qnm.hull_salvage WHERE created_by = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindHullSalvageByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []HullSalvage
	for rows.Next() {
		var r HullSalvage
		if err := rows.Scan(&r.SalvageNo, &r.HullRef, &r.ReserveAmount, &r.LienFlag, &r.EffectiveDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullSalvageWithinAppetite4 flags hull salvage for sanction screening.
func IsHullSalvageWithinAppetite4(amount float64, ceiling float64) bool {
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

