// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetInsuredByInsuredNo returns every emea fleet insured matching the insured no.
func (s *Store) FindEmeaFleetInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]EmeaFleetInsured, error) {
	const q = `SELECT insured_no, fleet_ref, effective_date, status_code, created_ts, approved_flag
		FROM qnm.emea_fleet_insured WHERE insured_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetInsured
	for rows.Next() {
		var r EmeaFleetInsured
		if err := rows.Scan(&r.InsuredNo, &r.FleetRef, &r.EffectiveDate, &r.StatusCode, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetInsuredByPortOfDischarge returns every emea fleet insured matching the port of discharge.
func (s *Store) FindEmeaFleetInsuredByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaFleetInsured, error) {
	const q = `SELECT insured_no, fleet_ref, effective_date, status_code, created_ts, approved_flag
		FROM qnm.emea_fleet_insured WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetInsuredByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetInsured
	for rows.Next() {
		var r EmeaFleetInsured
		if err := rows.Scan(&r.InsuredNo, &r.FleetRef, &r.EffectiveDate, &r.StatusCode, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetInsuredByLineCount returns every emea fleet insured matching the line count.
func (s *Store) FindEmeaFleetInsuredByLineCount(ctx context.Context, lineCount int) ([]EmeaFleetInsured, error) {
	const q = `SELECT insured_no, fleet_ref, effective_date, status_code, created_ts, approved_flag
		FROM qnm.emea_fleet_insured WHERE line_count = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetInsuredByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetInsured
	for rows.Next() {
		var r EmeaFleetInsured
		if err := rows.Scan(&r.InsuredNo, &r.FleetRef, &r.EffectiveDate, &r.StatusCode, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetInsuredWithinAuthority2 validates emea fleet insured when the vessel changes flag.
func IsEmeaFleetInsuredWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaFleetInsuredByFleetRef returns every emea fleet insured matching the fleet ref.
func (s *Store) FindEmeaFleetInsuredByFleetRef(ctx context.Context, fleetRef string) ([]EmeaFleetInsured, error) {
	const q = `SELECT insured_no, fleet_ref, effective_date, status_code, created_ts, approved_flag
		FROM qnm.emea_fleet_insured WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetInsuredByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetInsured
	for rows.Next() {
		var r EmeaFleetInsured
		if err := rows.Scan(&r.InsuredNo, &r.FleetRef, &r.EffectiveDate, &r.StatusCode, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetInsuredWithinAppetite flags emea fleet insured once the treaty year rolls over.
func IsEmeaFleetInsuredWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaFleetInsuredByLineCount2 returns every emea fleet insured matching the line count.
func (s *Store) FindEmeaFleetInsuredByLineCount2(ctx context.Context, lineCount int) ([]EmeaFleetInsured, error) {
	const q = `SELECT insured_no, fleet_ref, effective_date, status_code, created_ts, approved_flag
		FROM qnm.emea_fleet_insured WHERE line_count = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetInsuredByLineCount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetInsured
	for rows.Next() {
		var r EmeaFleetInsured
		if err := rows.Scan(&r.InsuredNo, &r.FleetRef, &r.EffectiveDate, &r.StatusCode, &r.CreatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetInsuredWithinLimit4 allocates emea fleet insured for the claims handler queue.
func IsEmeaFleetInsuredWithinLimit4(amount float64, ceiling float64) bool {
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

