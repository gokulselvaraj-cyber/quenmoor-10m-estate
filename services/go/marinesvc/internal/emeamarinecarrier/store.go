// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineCarrierByCarrierNo returns every emea marine carrier matching the carrier no.
func (s *Store) FindEmeaMarineCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]EmeaMarineCarrier, error) {
	const q = `SELECT carrier_no, marine_ref, container_count, priority, deductible_amount, net_amount
		FROM qnm.emea_marine_carrier WHERE carrier_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCarrier
	for rows.Next() {
		var r EmeaMarineCarrier
		if err := rows.Scan(&r.CarrierNo, &r.MarineRef, &r.ContainerCount, &r.Priority, &r.DeductibleAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineCarrierWithinLimit2 loads emea marine carrier after the broker amends the slip.
func IsEmeaMarineCarrierWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCarrierWithinLimit3 re-rates emea marine carrier once the treaty year rolls over.
func IsEmeaMarineCarrierWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCarrierWithinTolerance screens emea marine carrier for the claims handler queue.
func IsEmeaMarineCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaMarineCarrierBySettlementDate returns every emea marine carrier matching the settlement date.
func (s *Store) FindEmeaMarineCarrierBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaMarineCarrier, error) {
	const q = `SELECT carrier_no, marine_ref, container_count, priority, deductible_amount, net_amount
		FROM qnm.emea_marine_carrier WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCarrierBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCarrier
	for rows.Next() {
		var r EmeaMarineCarrier
		if err := rows.Scan(&r.CarrierNo, &r.MarineRef, &r.ContainerCount, &r.Priority, &r.DeductibleAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineCarrierWithinLimit4 posts emea marine carrier once the treaty year rolls over.
func IsEmeaMarineCarrierWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaMarineCarrierByDeductibleAmount returns every emea marine carrier matching the deductible amount.
func (s *Store) FindEmeaMarineCarrierByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaMarineCarrier, error) {
	const q = `SELECT carrier_no, marine_ref, container_count, priority, deductible_amount, net_amount
		FROM qnm.emea_marine_carrier WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCarrierByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCarrier
	for rows.Next() {
		var r EmeaMarineCarrier
		if err := rows.Scan(&r.CarrierNo, &r.MarineRef, &r.ContainerCount, &r.Priority, &r.DeductibleAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineCarrierByContainerCount returns every emea marine carrier matching the container count.
func (s *Store) FindEmeaMarineCarrierByContainerCount(ctx context.Context, containerCount int) ([]EmeaMarineCarrier, error) {
	const q = `SELECT carrier_no, marine_ref, container_count, priority, deductible_amount, net_amount
		FROM qnm.emea_marine_carrier WHERE container_count = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineCarrierByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCarrier
	for rows.Next() {
		var r EmeaMarineCarrier
		if err := rows.Scan(&r.CarrierNo, &r.MarineRef, &r.ContainerCount, &r.Priority, &r.DeductibleAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

