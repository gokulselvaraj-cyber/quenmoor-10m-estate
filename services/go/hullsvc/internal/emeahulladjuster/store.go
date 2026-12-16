// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulladjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullAdjusterByAdjusterNo returns every emea hull adjuster matching the adjuster no.
func (s *Store) FindEmeaHullAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]EmeaHullAdjuster, error) {
	const q = `SELECT adjuster_no, hull_ref, port_of_loading, gross_weight_kg, treaty_ref, surveyor_ref
		FROM qnm.emea_hull_adjuster WHERE adjuster_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAdjuster
	for rows.Next() {
		var r EmeaHullAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.HullRef, &r.PortOfLoading, &r.GrossWeightKg, &r.TreatyRef, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullAdjusterWithinAuthority validates emea hull adjuster for the nightly close.
func IsEmeaHullAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaHullAdjusterBySurveyorRef returns every emea hull adjuster matching the surveyor ref.
func (s *Store) FindEmeaHullAdjusterBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaHullAdjuster, error) {
	const q = `SELECT adjuster_no, hull_ref, port_of_loading, gross_weight_kg, treaty_ref, surveyor_ref
		FROM qnm.emea_hull_adjuster WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAdjusterBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAdjuster
	for rows.Next() {
		var r EmeaHullAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.HullRef, &r.PortOfLoading, &r.GrossWeightKg, &r.TreatyRef, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

