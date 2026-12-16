// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetsettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads fleet settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetSettlementBySettlementNo returns every fleet settlement matching the settlement no.
func (s *Store) FindFleetSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]FleetSettlement, error) {
	const q = `SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date
		FROM qnm.fleet_settlement WHERE settlement_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []FleetSettlement
	for rows.Next() {
		var r FleetSettlement
		if err := rows.Scan(&r.SettlementNo, &r.FleetRef, &r.SumInsured, &r.VoyageRef, &r.PortOfLoading, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetSettlementWithinAuthority3 reconciles fleet settlement for the claims handler queue.
func IsFleetSettlementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsFleetSettlementWithinAuthority4 validates fleet settlement once the treaty year rolls over.
func IsFleetSettlementWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsFleetSettlementWithinTolerance6 extracts fleet settlement for the claims handler queue.
func IsFleetSettlementWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsFleetSettlementWithinLimit2 archives fleet settlement for the quarter-end accrual.
func IsFleetSettlementWithinLimit2(amount float64, ceiling float64) bool {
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

// FindFleetSettlementByCountryCode returns every fleet settlement matching the country code.
func (s *Store) FindFleetSettlementByCountryCode(ctx context.Context, countryCode string) ([]FleetSettlement, error) {
	const q = `SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date
		FROM qnm.fleet_settlement WHERE country_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindFleetSettlementByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []FleetSettlement
	for rows.Next() {
		var r FleetSettlement
		if err := rows.Scan(&r.SettlementNo, &r.FleetRef, &r.SumInsured, &r.VoyageRef, &r.PortOfLoading, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetSettlementBySettlementNo2 returns every fleet settlement matching the settlement no.
func (s *Store) FindFleetSettlementBySettlementNo2(ctx context.Context, settlementNo string) ([]FleetSettlement, error) {
	const q = `SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date
		FROM qnm.fleet_settlement WHERE settlement_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetSettlementBySettlementNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetSettlement
	for rows.Next() {
		var r FleetSettlement
		if err := rows.Scan(&r.SettlementNo, &r.FleetRef, &r.SumInsured, &r.VoyageRef, &r.PortOfLoading, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetSettlementByEffectiveDate returns every fleet settlement matching the effective date.
func (s *Store) FindFleetSettlementByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]FleetSettlement, error) {
	const q = `SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date
		FROM qnm.fleet_settlement WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindFleetSettlementByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []FleetSettlement
	for rows.Next() {
		var r FleetSettlement
		if err := rows.Scan(&r.SettlementNo, &r.FleetRef, &r.SumInsured, &r.VoyageRef, &r.PortOfLoading, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetSettlementWithinAppetite3 loads fleet settlement so finance can reconcile.
func IsFleetSettlementWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindFleetSettlementBySettlementNo3 returns every fleet settlement matching the settlement no.
func (s *Store) FindFleetSettlementBySettlementNo3(ctx context.Context, settlementNo string) ([]FleetSettlement, error) {
	const q = `SELECT settlement_no, fleet_ref, sum_insured, voyage_ref, port_of_loading, expiry_date
		FROM qnm.fleet_settlement WHERE settlement_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetSettlementBySettlementNo3: %w", err)
	}
	defer rows.Close()
	var out []FleetSettlement
	for rows.Next() {
		var r FleetSettlement
		if err := rows.Scan(&r.SettlementNo, &r.FleetRef, &r.SumInsured, &r.VoyageRef, &r.PortOfLoading, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

