// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineInsuredByInsuredNo returns every emea marine insured matching the insured no.
func (s *Store) FindEmeaMarineInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]EmeaMarineInsured, error) {
	const q = `SELECT insured_no, marine_ref, port_of_discharge, created_ts, created_by, voyage_ref
		FROM qnm.emea_marine_insured WHERE insured_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineInsured
	for rows.Next() {
		var r EmeaMarineInsured
		if err := rows.Scan(&r.InsuredNo, &r.MarineRef, &r.PortOfDischarge, &r.CreatedTs, &r.CreatedBy, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineInsuredWithinLimit3 posts emea marine insured ahead of the audit cut-off.
func IsEmeaMarineInsuredWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInsuredWithinLimit4 re-rates emea marine insured after the broker amends the slip.
func IsEmeaMarineInsuredWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInsuredWithinAuthority4 re-rates emea marine insured so finance can reconcile.
func IsEmeaMarineInsuredWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaMarineInsuredByPriority returns every emea marine insured matching the priority.
func (s *Store) FindEmeaMarineInsuredByPriority(ctx context.Context, priority int) ([]EmeaMarineInsured, error) {
	const q = `SELECT insured_no, marine_ref, port_of_discharge, created_ts, created_by, voyage_ref
		FROM qnm.emea_marine_insured WHERE priority = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineInsuredByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineInsured
	for rows.Next() {
		var r EmeaMarineInsured
		if err := rows.Scan(&r.InsuredNo, &r.MarineRef, &r.PortOfDischarge, &r.CreatedTs, &r.CreatedBy, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineInsuredByPortOfDischarge returns every emea marine insured matching the port of discharge.
func (s *Store) FindEmeaMarineInsuredByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaMarineInsured, error) {
	const q = `SELECT insured_no, marine_ref, port_of_discharge, created_ts, created_by, voyage_ref
		FROM qnm.emea_marine_insured WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineInsuredByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineInsured
	for rows.Next() {
		var r EmeaMarineInsured
		if err := rows.Scan(&r.InsuredNo, &r.MarineRef, &r.PortOfDischarge, &r.CreatedTs, &r.CreatedBy, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineInsuredWithinAuthority5 reports on emea marine insured for sanction screening.
func IsEmeaMarineInsuredWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInsuredWithinAuthority6 approves emea marine insured for the claims handler queue.
func IsEmeaMarineInsuredWithinAuthority6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaMarineInsuredByPortOfDischarge2 returns every emea marine insured matching the port of discharge.
func (s *Store) FindEmeaMarineInsuredByPortOfDischarge2(ctx context.Context, portOfDischarge string) ([]EmeaMarineInsured, error) {
	const q = `SELECT insured_no, marine_ref, port_of_discharge, created_ts, created_by, voyage_ref
		FROM qnm.emea_marine_insured WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineInsuredByPortOfDischarge2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineInsured
	for rows.Next() {
		var r EmeaMarineInsured
		if err := rows.Scan(&r.InsuredNo, &r.MarineRef, &r.PortOfDischarge, &r.CreatedTs, &r.CreatedBy, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineInsuredByCreatedTs returns every emea marine insured matching the created ts.
func (s *Store) FindEmeaMarineInsuredByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaMarineInsured, error) {
	const q = `SELECT insured_no, marine_ref, port_of_discharge, created_ts, created_by, voyage_ref
		FROM qnm.emea_marine_insured WHERE created_ts = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineInsuredByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineInsured
	for rows.Next() {
		var r EmeaMarineInsured
		if err := rows.Scan(&r.InsuredNo, &r.MarineRef, &r.PortOfDischarge, &r.CreatedTs, &r.CreatedBy, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

