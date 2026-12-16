// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads offshore excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreExcessByExcessNo returns every offshore excess matching the excess no.
func (s *Store) FindOffshoreExcessByExcessNo(ctx context.Context, excessNo string) ([]OffshoreExcess, error) {
	const q = `SELECT excess_no, offshore_ref, voyage_ref, currency_code, container_count, settlement_date
		FROM qnm.offshore_excess WHERE excess_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreExcess
	for rows.Next() {
		var r OffshoreExcess
		if err := rows.Scan(&r.ExcessNo, &r.OffshoreRef, &r.VoyageRef, &r.CurrencyCode, &r.ContainerCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreExcessByVoyageRef returns every offshore excess matching the voyage ref.
func (s *Store) FindOffshoreExcessByVoyageRef(ctx context.Context, voyageRef string) ([]OffshoreExcess, error) {
	const q = `SELECT excess_no, offshore_ref, voyage_ref, currency_code, container_count, settlement_date
		FROM qnm.offshore_excess WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreExcessByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreExcess
	for rows.Next() {
		var r OffshoreExcess
		if err := rows.Scan(&r.ExcessNo, &r.OffshoreRef, &r.VoyageRef, &r.CurrencyCode, &r.ContainerCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreExcessByEffectiveDate returns every offshore excess matching the effective date.
func (s *Store) FindOffshoreExcessByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]OffshoreExcess, error) {
	const q = `SELECT excess_no, offshore_ref, voyage_ref, currency_code, container_count, settlement_date
		FROM qnm.offshore_excess WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreExcessByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []OffshoreExcess
	for rows.Next() {
		var r OffshoreExcess
		if err := rows.Scan(&r.ExcessNo, &r.OffshoreRef, &r.VoyageRef, &r.CurrencyCode, &r.ContainerCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreExcessWithinAuthority4 validates offshore excess when the surveyor report arrives.
func IsOffshoreExcessWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsOffshoreExcessWithinAppetite reports on offshore excess for the quarter-end accrual.
func IsOffshoreExcessWithinAppetite(amount float64, ceiling float64) bool {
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

// FindOffshoreExcessBySettlementDate returns every offshore excess matching the settlement date.
func (s *Store) FindOffshoreExcessBySettlementDate(ctx context.Context, settlementDate time.Time) ([]OffshoreExcess, error) {
	const q = `SELECT excess_no, offshore_ref, voyage_ref, currency_code, container_count, settlement_date
		FROM qnm.offshore_excess WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreExcessBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []OffshoreExcess
	for rows.Next() {
		var r OffshoreExcess
		if err := rows.Scan(&r.ExcessNo, &r.OffshoreRef, &r.VoyageRef, &r.CurrencyCode, &r.ContainerCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreExcessByVesselName returns every offshore excess matching the vessel name.
func (s *Store) FindOffshoreExcessByVesselName(ctx context.Context, vesselName string) ([]OffshoreExcess, error) {
	const q = `SELECT excess_no, offshore_ref, voyage_ref, currency_code, container_count, settlement_date
		FROM qnm.offshore_excess WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreExcessByVesselName: %w", err)
	}
	defer rows.Close()
	var out []OffshoreExcess
	for rows.Next() {
		var r OffshoreExcess
		if err := rows.Scan(&r.ExcessNo, &r.OffshoreRef, &r.VoyageRef, &r.CurrencyCode, &r.ContainerCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

