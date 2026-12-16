// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandRetrocessionByRetrocessionNo returns every emea inland retrocession matching the retrocession no.
func (s *Store) FindEmeaInlandRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]EmeaInlandRetrocession, error) {
	const q = `SELECT retrocession_no, inland_ref, country_code, remarks, settlement_date, container_count
		FROM qnm.emea_inland_retrocession WHERE retrocession_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRetrocession
	for rows.Next() {
		var r EmeaInlandRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.InlandRef, &r.CountryCode, &r.Remarks, &r.SettlementDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandRetrocessionWithinTolerance4 validates emea inland retrocession for the quarter-end accrual.
func IsEmeaInlandRetrocessionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRetrocessionWithinTolerance5 reports on emea inland retrocession for the nightly close.
func IsEmeaInlandRetrocessionWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaInlandRetrocessionByPriority returns every emea inland retrocession matching the priority.
func (s *Store) FindEmeaInlandRetrocessionByPriority(ctx context.Context, priority int) ([]EmeaInlandRetrocession, error) {
	const q = `SELECT retrocession_no, inland_ref, country_code, remarks, settlement_date, container_count
		FROM qnm.emea_inland_retrocession WHERE priority = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRetrocessionByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRetrocession
	for rows.Next() {
		var r EmeaInlandRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.InlandRef, &r.CountryCode, &r.Remarks, &r.SettlementDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandRetrocessionWithinTolerance6 reconciles emea inland retrocession once the treaty year rolls over.
func IsEmeaInlandRetrocessionWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRetrocessionWithinLimit3 validates emea inland retrocession so finance can reconcile.
func IsEmeaInlandRetrocessionWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaInlandRetrocessionByGrossAmount returns every emea inland retrocession matching the gross amount.
func (s *Store) FindEmeaInlandRetrocessionByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaInlandRetrocession, error) {
	const q = `SELECT retrocession_no, inland_ref, country_code, remarks, settlement_date, container_count
		FROM qnm.emea_inland_retrocession WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandRetrocessionByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandRetrocession
	for rows.Next() {
		var r EmeaInlandRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.InlandRef, &r.CountryCode, &r.Remarks, &r.SettlementDate, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

