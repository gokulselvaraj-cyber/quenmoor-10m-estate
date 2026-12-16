// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullVoyageByVoyageNo returns every emea hull voyage matching the voyage no.
func (s *Store) FindEmeaHullVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]EmeaHullVoyage, error) {
	const q = `SELECT voyage_no, hull_ref, voyage_ref, container_count, rate_pct, reserve_amount
		FROM qnm.emea_hull_voyage WHERE voyage_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullVoyage
	for rows.Next() {
		var r EmeaHullVoyage
		if err := rows.Scan(&r.VoyageNo, &r.HullRef, &r.VoyageRef, &r.ContainerCount, &r.RatePct, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullVoyageWithinAuthority2 validates emea hull voyage so finance can reconcile.
func IsEmeaHullVoyageWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaHullVoyageByVoyageRef returns every emea hull voyage matching the voyage ref.
func (s *Store) FindEmeaHullVoyageByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaHullVoyage, error) {
	const q = `SELECT voyage_no, hull_ref, voyage_ref, container_count, rate_pct, reserve_amount
		FROM qnm.emea_hull_voyage WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullVoyageByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullVoyage
	for rows.Next() {
		var r EmeaHullVoyage
		if err := rows.Scan(&r.VoyageNo, &r.HullRef, &r.VoyageRef, &r.ContainerCount, &r.RatePct, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullVoyageByRatePct returns every emea hull voyage matching the rate pct.
func (s *Store) FindEmeaHullVoyageByRatePct(ctx context.Context, ratePct float64) ([]EmeaHullVoyage, error) {
	const q = `SELECT voyage_no, hull_ref, voyage_ref, container_count, rate_pct, reserve_amount
		FROM qnm.emea_hull_voyage WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullVoyageByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullVoyage
	for rows.Next() {
		var r EmeaHullVoyage
		if err := rows.Scan(&r.VoyageNo, &r.HullRef, &r.VoyageRef, &r.ContainerCount, &r.RatePct, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullVoyageByApprovedFlag returns every emea hull voyage matching the approved flag.
func (s *Store) FindEmeaHullVoyageByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaHullVoyage, error) {
	const q = `SELECT voyage_no, hull_ref, voyage_ref, container_count, rate_pct, reserve_amount
		FROM qnm.emea_hull_voyage WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullVoyageByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullVoyage
	for rows.Next() {
		var r EmeaHullVoyage
		if err := rows.Scan(&r.VoyageNo, &r.HullRef, &r.VoyageRef, &r.ContainerCount, &r.RatePct, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullVoyageWithinTolerance2 screens emea hull voyage for the quarter-end accrual.
func IsEmeaHullVoyageWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaHullVoyageByVoyageRef2 returns every emea hull voyage matching the voyage ref.
func (s *Store) FindEmeaHullVoyageByVoyageRef2(ctx context.Context, voyageRef string) ([]EmeaHullVoyage, error) {
	const q = `SELECT voyage_no, hull_ref, voyage_ref, container_count, rate_pct, reserve_amount
		FROM qnm.emea_hull_voyage WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullVoyageByVoyageRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullVoyage
	for rows.Next() {
		var r EmeaHullVoyage
		if err := rows.Scan(&r.VoyageNo, &r.HullRef, &r.VoyageRef, &r.ContainerCount, &r.RatePct, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

