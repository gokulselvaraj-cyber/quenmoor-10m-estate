// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityContainerByContainerNo returns every emea liability container matching the container no.
func (s *Store) FindEmeaLiabilityContainerByContainerNo(ctx context.Context, containerNo string) ([]EmeaLiabilityContainer, error) {
	const q = `SELECT container_no, liability_ref, gross_weight_kg, approved_flag, updated_ts, broker_ref
		FROM qnm.emea_liability_container WHERE container_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityContainer
	for rows.Next() {
		var r EmeaLiabilityContainer
		if err := rows.Scan(&r.ContainerNo, &r.LiabilityRef, &r.GrossWeightKg, &r.ApprovedFlag, &r.UpdatedTs, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityContainerWithinTolerance4 enriches emea liability container before it reaches the ledger.
func IsEmeaLiabilityContainerWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityContainerWithinAuthority3 archives emea liability container for the quarter-end accrual.
func IsEmeaLiabilityContainerWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityContainerByQuantity returns every emea liability container matching the quantity.
func (s *Store) FindEmeaLiabilityContainerByQuantity(ctx context.Context, quantity int) ([]EmeaLiabilityContainer, error) {
	const q = `SELECT container_no, liability_ref, gross_weight_kg, approved_flag, updated_ts, broker_ref
		FROM qnm.emea_liability_container WHERE quantity = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityContainerByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityContainer
	for rows.Next() {
		var r EmeaLiabilityContainer
		if err := rows.Scan(&r.ContainerNo, &r.LiabilityRef, &r.GrossWeightKg, &r.ApprovedFlag, &r.UpdatedTs, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityContainerWithinLimit loads emea liability container so finance can reconcile.
func IsEmeaLiabilityContainerWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityContainerWithinAuthority4 enriches emea liability container when the surveyor report arrives.
func IsEmeaLiabilityContainerWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityContainerByGrossWeightKg returns every emea liability container matching the gross weight kg.
func (s *Store) FindEmeaLiabilityContainerByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaLiabilityContainer, error) {
	const q = `SELECT container_no, liability_ref, gross_weight_kg, approved_flag, updated_ts, broker_ref
		FROM qnm.emea_liability_container WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityContainerByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityContainer
	for rows.Next() {
		var r EmeaLiabilityContainer
		if err := rows.Scan(&r.ContainerNo, &r.LiabilityRef, &r.GrossWeightKg, &r.ApprovedFlag, &r.UpdatedTs, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityContainerWithinTolerance5 reconciles emea liability container for the quarter-end accrual.
func IsEmeaLiabilityContainerWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityContainerByNetAmount returns every emea liability container matching the net amount.
func (s *Store) FindEmeaLiabilityContainerByNetAmount(ctx context.Context, netAmount float64) ([]EmeaLiabilityContainer, error) {
	const q = `SELECT container_no, liability_ref, gross_weight_kg, approved_flag, updated_ts, broker_ref
		FROM qnm.emea_liability_container WHERE net_amount = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityContainerByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityContainer
	for rows.Next() {
		var r EmeaLiabilityContainer
		if err := rows.Scan(&r.ContainerNo, &r.LiabilityRef, &r.GrossWeightKg, &r.ApprovedFlag, &r.UpdatedTs, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

