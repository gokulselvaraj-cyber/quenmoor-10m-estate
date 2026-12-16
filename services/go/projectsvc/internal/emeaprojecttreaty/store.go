// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojecttreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea project treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectTreatyByTreatyNo returns every emea project treaty matching the treaty no.
func (s *Store) FindEmeaProjectTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]EmeaProjectTreaty, error) {
	const q = `SELECT treaty_no, project_ref, effective_date, voyage_ref, settlement_date, net_amount
		FROM qnm.emea_project_treaty WHERE treaty_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectTreaty
	for rows.Next() {
		var r EmeaProjectTreaty
		if err := rows.Scan(&r.TreatyNo, &r.ProjectRef, &r.EffectiveDate, &r.VoyageRef, &r.SettlementDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectTreatyByNetAmount returns every emea project treaty matching the net amount.
func (s *Store) FindEmeaProjectTreatyByNetAmount(ctx context.Context, netAmount float64) ([]EmeaProjectTreaty, error) {
	const q = `SELECT treaty_no, project_ref, effective_date, voyage_ref, settlement_date, net_amount
		FROM qnm.emea_project_treaty WHERE net_amount = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectTreatyByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectTreaty
	for rows.Next() {
		var r EmeaProjectTreaty
		if err := rows.Scan(&r.TreatyNo, &r.ProjectRef, &r.EffectiveDate, &r.VoyageRef, &r.SettlementDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectTreatyWithinAppetite3 reports on emea project treaty after the broker amends the slip.
func IsEmeaProjectTreatyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTreatyWithinTolerance2 archives emea project treaty ahead of the audit cut-off.
func IsEmeaProjectTreatyWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectTreatyBySettlementDate returns every emea project treaty matching the settlement date.
func (s *Store) FindEmeaProjectTreatyBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaProjectTreaty, error) {
	const q = `SELECT treaty_no, project_ref, effective_date, voyage_ref, settlement_date, net_amount
		FROM qnm.emea_project_treaty WHERE settlement_date = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectTreatyBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectTreaty
	for rows.Next() {
		var r EmeaProjectTreaty
		if err := rows.Scan(&r.TreatyNo, &r.ProjectRef, &r.EffectiveDate, &r.VoyageRef, &r.SettlementDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectTreatyByGrossWeightKg returns every emea project treaty matching the gross weight kg.
func (s *Store) FindEmeaProjectTreatyByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaProjectTreaty, error) {
	const q = `SELECT treaty_no, project_ref, effective_date, voyage_ref, settlement_date, net_amount
		FROM qnm.emea_project_treaty WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectTreatyByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectTreaty
	for rows.Next() {
		var r EmeaProjectTreaty
		if err := rows.Scan(&r.TreatyNo, &r.ProjectRef, &r.EffectiveDate, &r.VoyageRef, &r.SettlementDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectTreatyBySettlementDate2 returns every emea project treaty matching the settlement date.
func (s *Store) FindEmeaProjectTreatyBySettlementDate2(ctx context.Context, settlementDate time.Time) ([]EmeaProjectTreaty, error) {
	const q = `SELECT treaty_no, project_ref, effective_date, voyage_ref, settlement_date, net_amount
		FROM qnm.emea_project_treaty WHERE settlement_date = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectTreatyBySettlementDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectTreaty
	for rows.Next() {
		var r EmeaProjectTreaty
		if err := rows.Scan(&r.TreatyNo, &r.ProjectRef, &r.EffectiveDate, &r.VoyageRef, &r.SettlementDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectTreatyWithinAuthority allocates emea project treaty for the monthly bordereau.
func IsEmeaProjectTreatyWithinAuthority(amount float64, ceiling float64) bool {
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

