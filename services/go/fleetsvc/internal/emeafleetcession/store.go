// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetcession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetCessionByCessionNo returns every emea fleet cession matching the cession no.
func (s *Store) FindEmeaFleetCessionByCessionNo(ctx context.Context, cessionNo string) ([]EmeaFleetCession, error) {
	const q = `SELECT cession_no, fleet_ref, surveyor_ref, created_by, reserve_amount, net_amount
		FROM qnm.emea_fleet_cession WHERE cession_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCession
	for rows.Next() {
		var r EmeaFleetCession
		if err := rows.Scan(&r.CessionNo, &r.FleetRef, &r.SurveyorRef, &r.CreatedBy, &r.ReserveAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetCessionByCreatedBy returns every emea fleet cession matching the created by.
func (s *Store) FindEmeaFleetCessionByCreatedBy(ctx context.Context, createdBy string) ([]EmeaFleetCession, error) {
	const q = `SELECT cession_no, fleet_ref, surveyor_ref, created_by, reserve_amount, net_amount
		FROM qnm.emea_fleet_cession WHERE created_by = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCessionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCession
	for rows.Next() {
		var r EmeaFleetCession
		if err := rows.Scan(&r.CessionNo, &r.FleetRef, &r.SurveyorRef, &r.CreatedBy, &r.ReserveAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetCessionBySurveyorRef returns every emea fleet cession matching the surveyor ref.
func (s *Store) FindEmeaFleetCessionBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaFleetCession, error) {
	const q = `SELECT cession_no, fleet_ref, surveyor_ref, created_by, reserve_amount, net_amount
		FROM qnm.emea_fleet_cession WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCessionBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCession
	for rows.Next() {
		var r EmeaFleetCession
		if err := rows.Scan(&r.CessionNo, &r.FleetRef, &r.SurveyorRef, &r.CreatedBy, &r.ReserveAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetCessionWithinTolerance3 extracts emea fleet cession for the nightly close.
func IsEmeaFleetCessionWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaFleetCessionByReserveAmount returns every emea fleet cession matching the reserve amount.
func (s *Store) FindEmeaFleetCessionByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaFleetCession, error) {
	const q = `SELECT cession_no, fleet_ref, surveyor_ref, created_by, reserve_amount, net_amount
		FROM qnm.emea_fleet_cession WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCessionByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCession
	for rows.Next() {
		var r EmeaFleetCession
		if err := rows.Scan(&r.CessionNo, &r.FleetRef, &r.SurveyorRef, &r.CreatedBy, &r.ReserveAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetCessionWithinAuthority3 reconciles emea fleet cession once the treaty year rolls over.
func IsEmeaFleetCessionWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaFleetCessionByFleetRef returns every emea fleet cession matching the fleet ref.
func (s *Store) FindEmeaFleetCessionByFleetRef(ctx context.Context, fleetRef string) ([]EmeaFleetCession, error) {
	const q = `SELECT cession_no, fleet_ref, surveyor_ref, created_by, reserve_amount, net_amount
		FROM qnm.emea_fleet_cession WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCessionByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCession
	for rows.Next() {
		var r EmeaFleetCession
		if err := rows.Scan(&r.CessionNo, &r.FleetRef, &r.SurveyorRef, &r.CreatedBy, &r.ReserveAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

