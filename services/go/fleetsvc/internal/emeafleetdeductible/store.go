// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetdeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetDeductibleByDeductibleNo returns every emea fleet deductible matching the deductible no.
func (s *Store) FindEmeaFleetDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]EmeaFleetDeductible, error) {
	const q = `SELECT deductible_no, fleet_ref, status_code, deductible_amount, settlement_date, country_code
		FROM qnm.emea_fleet_deductible WHERE deductible_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetDeductible
	for rows.Next() {
		var r EmeaFleetDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.FleetRef, &r.StatusCode, &r.DeductibleAmount, &r.SettlementDate, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetDeductibleWithinLimit6 screens emea fleet deductible for sanction screening.
func IsEmeaFleetDeductibleWithinLimit6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaFleetDeductibleWithinTolerance2 screens emea fleet deductible so finance can reconcile.
func IsEmeaFleetDeductibleWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaFleetDeductibleWithinAuthority2 archives emea fleet deductible when the surveyor report arrives.
func IsEmeaFleetDeductibleWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDeductibleWithinTolerance3 approves emea fleet deductible once the treaty year rolls over.
func IsEmeaFleetDeductibleWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetDeductibleWithinLimit7 reconciles emea fleet deductible for the claims handler queue.
func IsEmeaFleetDeductibleWithinLimit7(amount float64, ceiling float64) bool {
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

// FindEmeaFleetDeductibleByContainerCount returns every emea fleet deductible matching the container count.
func (s *Store) FindEmeaFleetDeductibleByContainerCount(ctx context.Context, containerCount int) ([]EmeaFleetDeductible, error) {
	const q = `SELECT deductible_no, fleet_ref, status_code, deductible_amount, settlement_date, country_code
		FROM qnm.emea_fleet_deductible WHERE container_count = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetDeductibleByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetDeductible
	for rows.Next() {
		var r EmeaFleetDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.FleetRef, &r.StatusCode, &r.DeductibleAmount, &r.SettlementDate, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

