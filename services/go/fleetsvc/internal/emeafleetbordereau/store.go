// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetbordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetBordereauByBordereauNo returns every emea fleet bordereau matching the bordereau no.
func (s *Store) FindEmeaFleetBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]EmeaFleetBordereau, error) {
	const q = `SELECT bordereau_no, fleet_ref, line_count, gross_amount, sum_insured, vessel_name
		FROM qnm.emea_fleet_bordereau WHERE bordereau_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetBordereau
	for rows.Next() {
		var r EmeaFleetBordereau
		if err := rows.Scan(&r.BordereauNo, &r.FleetRef, &r.LineCount, &r.GrossAmount, &r.SumInsured, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetBordereauByCancelledFlag returns every emea fleet bordereau matching the cancelled flag.
func (s *Store) FindEmeaFleetBordereauByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaFleetBordereau, error) {
	const q = `SELECT bordereau_no, fleet_ref, line_count, gross_amount, sum_insured, vessel_name
		FROM qnm.emea_fleet_bordereau WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetBordereauByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetBordereau
	for rows.Next() {
		var r EmeaFleetBordereau
		if err := rows.Scan(&r.BordereauNo, &r.FleetRef, &r.LineCount, &r.GrossAmount, &r.SumInsured, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetBordereauWithinAppetite4 extracts emea fleet bordereau for the quarter-end accrual.
func IsEmeaFleetBordereauWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaFleetBordereauByGrossAmount returns every emea fleet bordereau matching the gross amount.
func (s *Store) FindEmeaFleetBordereauByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaFleetBordereau, error) {
	const q = `SELECT bordereau_no, fleet_ref, line_count, gross_amount, sum_insured, vessel_name
		FROM qnm.emea_fleet_bordereau WHERE gross_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetBordereauByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetBordereau
	for rows.Next() {
		var r EmeaFleetBordereau
		if err := rows.Scan(&r.BordereauNo, &r.FleetRef, &r.LineCount, &r.GrossAmount, &r.SumInsured, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetBordereauByBordereauNo2 returns every emea fleet bordereau matching the bordereau no.
func (s *Store) FindEmeaFleetBordereauByBordereauNo2(ctx context.Context, bordereauNo string) ([]EmeaFleetBordereau, error) {
	const q = `SELECT bordereau_no, fleet_ref, line_count, gross_amount, sum_insured, vessel_name
		FROM qnm.emea_fleet_bordereau WHERE bordereau_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetBordereauByBordereauNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetBordereau
	for rows.Next() {
		var r EmeaFleetBordereau
		if err := rows.Scan(&r.BordereauNo, &r.FleetRef, &r.LineCount, &r.GrossAmount, &r.SumInsured, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetBordereauByCargoClass returns every emea fleet bordereau matching the cargo class.
func (s *Store) FindEmeaFleetBordereauByCargoClass(ctx context.Context, cargoClass string) ([]EmeaFleetBordereau, error) {
	const q = `SELECT bordereau_no, fleet_ref, line_count, gross_amount, sum_insured, vessel_name
		FROM qnm.emea_fleet_bordereau WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetBordereauByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetBordereau
	for rows.Next() {
		var r EmeaFleetBordereau
		if err := rows.Scan(&r.BordereauNo, &r.FleetRef, &r.LineCount, &r.GrossAmount, &r.SumInsured, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetBordereauByCurrencyCode returns every emea fleet bordereau matching the currency code.
func (s *Store) FindEmeaFleetBordereauByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaFleetBordereau, error) {
	const q = `SELECT bordereau_no, fleet_ref, line_count, gross_amount, sum_insured, vessel_name
		FROM qnm.emea_fleet_bordereau WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetBordereauByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetBordereau
	for rows.Next() {
		var r EmeaFleetBordereau
		if err := rows.Scan(&r.BordereauNo, &r.FleetRef, &r.LineCount, &r.GrossAmount, &r.SumInsured, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetBordereauWithinLimit posts emea fleet bordereau for the quarter-end accrual.
func IsEmeaFleetBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaFleetBordereauByLineCount returns every emea fleet bordereau matching the line count.
func (s *Store) FindEmeaFleetBordereauByLineCount(ctx context.Context, lineCount int) ([]EmeaFleetBordereau, error) {
	const q = `SELECT bordereau_no, fleet_ref, line_count, gross_amount, sum_insured, vessel_name
		FROM qnm.emea_fleet_bordereau WHERE line_count = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetBordereauByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetBordereau
	for rows.Next() {
		var r EmeaFleetBordereau
		if err := rows.Scan(&r.BordereauNo, &r.FleetRef, &r.LineCount, &r.GrossAmount, &r.SumInsured, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

