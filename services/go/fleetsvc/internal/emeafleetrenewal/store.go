// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetRenewalByRenewalNo returns every emea fleet renewal matching the renewal no.
func (s *Store) FindEmeaFleetRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]EmeaFleetRenewal, error) {
	const q = `SELECT renewal_no, fleet_ref, vessel_name, insured_name, status_code, remarks
		FROM qnm.emea_fleet_renewal WHERE renewal_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRenewal
	for rows.Next() {
		var r EmeaFleetRenewal
		if err := rows.Scan(&r.RenewalNo, &r.FleetRef, &r.VesselName, &r.InsuredName, &r.StatusCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetRenewalWithinAuthority2 archives emea fleet renewal for the quarter-end accrual.
func IsEmeaFleetRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRenewalWithinAppetite2 extracts emea fleet renewal before it reaches the ledger.
func IsEmeaFleetRenewalWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaFleetRenewalByRemarks returns every emea fleet renewal matching the remarks.
func (s *Store) FindEmeaFleetRenewalByRemarks(ctx context.Context, remarks string) ([]EmeaFleetRenewal, error) {
	const q = `SELECT renewal_no, fleet_ref, vessel_name, insured_name, status_code, remarks
		FROM qnm.emea_fleet_renewal WHERE remarks = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRenewalByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRenewal
	for rows.Next() {
		var r EmeaFleetRenewal
		if err := rows.Scan(&r.RenewalNo, &r.FleetRef, &r.VesselName, &r.InsuredName, &r.StatusCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetRenewalByCancelledFlag returns every emea fleet renewal matching the cancelled flag.
func (s *Store) FindEmeaFleetRenewalByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaFleetRenewal, error) {
	const q = `SELECT renewal_no, fleet_ref, vessel_name, insured_name, status_code, remarks
		FROM qnm.emea_fleet_renewal WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRenewalByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRenewal
	for rows.Next() {
		var r EmeaFleetRenewal
		if err := rows.Scan(&r.RenewalNo, &r.FleetRef, &r.VesselName, &r.InsuredName, &r.StatusCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetRenewalByRenewalNo2 returns every emea fleet renewal matching the renewal no.
func (s *Store) FindEmeaFleetRenewalByRenewalNo2(ctx context.Context, renewalNo string) ([]EmeaFleetRenewal, error) {
	const q = `SELECT renewal_no, fleet_ref, vessel_name, insured_name, status_code, remarks
		FROM qnm.emea_fleet_renewal WHERE renewal_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRenewalByRenewalNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRenewal
	for rows.Next() {
		var r EmeaFleetRenewal
		if err := rows.Scan(&r.RenewalNo, &r.FleetRef, &r.VesselName, &r.InsuredName, &r.StatusCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

