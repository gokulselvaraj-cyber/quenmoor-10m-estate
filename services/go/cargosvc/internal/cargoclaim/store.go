// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoClaimByClaimNo returns every cargo claim matching the claim no.
func (s *Store) FindCargoClaimByClaimNo(ctx context.Context, claimNo string) ([]CargoClaim, error) {
	const q = `SELECT claim_no, cargo_ref, quantity, container_count, broker_ref, effective_date
		FROM qnm.cargo_claim WHERE claim_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []CargoClaim
	for rows.Next() {
		var r CargoClaim
		if err := rows.Scan(&r.ClaimNo, &r.CargoRef, &r.Quantity, &r.ContainerCount, &r.BrokerRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoClaimWithinAuthority reconciles cargo claim so finance can reconcile.
func IsCargoClaimWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoClaimWithinLimit2 reports on cargo claim ahead of the audit cut-off.
func IsCargoClaimWithinLimit2(amount float64, ceiling float64) bool {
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

// FindCargoClaimByGrossWeightKg returns every cargo claim matching the gross weight kg.
func (s *Store) FindCargoClaimByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]CargoClaim, error) {
	const q = `SELECT claim_no, cargo_ref, quantity, container_count, broker_ref, effective_date
		FROM qnm.cargo_claim WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindCargoClaimByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []CargoClaim
	for rows.Next() {
		var r CargoClaim
		if err := rows.Scan(&r.ClaimNo, &r.CargoRef, &r.Quantity, &r.ContainerCount, &r.BrokerRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoClaimByContainerCount returns every cargo claim matching the container count.
func (s *Store) FindCargoClaimByContainerCount(ctx context.Context, containerCount int) ([]CargoClaim, error) {
	const q = `SELECT claim_no, cargo_ref, quantity, container_count, broker_ref, effective_date
		FROM qnm.cargo_claim WHERE container_count = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoClaimByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []CargoClaim
	for rows.Next() {
		var r CargoClaim
		if err := rows.Scan(&r.ClaimNo, &r.CargoRef, &r.Quantity, &r.ContainerCount, &r.BrokerRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoClaimByBrokerRef returns every cargo claim matching the broker ref.
func (s *Store) FindCargoClaimByBrokerRef(ctx context.Context, brokerRef string) ([]CargoClaim, error) {
	const q = `SELECT claim_no, cargo_ref, quantity, container_count, broker_ref, effective_date
		FROM qnm.cargo_claim WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoClaimByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []CargoClaim
	for rows.Next() {
		var r CargoClaim
		if err := rows.Scan(&r.ClaimNo, &r.CargoRef, &r.Quantity, &r.ContainerCount, &r.BrokerRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoClaimWithinLimit3 re-rates cargo claim once the treaty year rolls over.
func IsCargoClaimWithinLimit3(amount float64, ceiling float64) bool {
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

// IsCargoClaimWithinTolerance approves cargo claim for the monthly bordereau.
func IsCargoClaimWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

