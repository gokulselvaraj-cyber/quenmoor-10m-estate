// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandcontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandContainerByContainerNo returns every emea inland container matching the container no.
func (s *Store) FindEmeaInlandContainerByContainerNo(ctx context.Context, containerNo string) ([]EmeaInlandContainer, error) {
	const q = `SELECT container_no, inland_ref, line_count, peril_code, net_amount, gross_amount
		FROM qnm.emea_inland_container WHERE container_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandContainer
	for rows.Next() {
		var r EmeaInlandContainer
		if err := rows.Scan(&r.ContainerNo, &r.InlandRef, &r.LineCount, &r.PerilCode, &r.NetAmount, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandContainerByCargoClass returns every emea inland container matching the cargo class.
func (s *Store) FindEmeaInlandContainerByCargoClass(ctx context.Context, cargoClass string) ([]EmeaInlandContainer, error) {
	const q = `SELECT container_no, inland_ref, line_count, peril_code, net_amount, gross_amount
		FROM qnm.emea_inland_container WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandContainerByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandContainer
	for rows.Next() {
		var r EmeaInlandContainer
		if err := rows.Scan(&r.ContainerNo, &r.InlandRef, &r.LineCount, &r.PerilCode, &r.NetAmount, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandContainerByNetAmount returns every emea inland container matching the net amount.
func (s *Store) FindEmeaInlandContainerByNetAmount(ctx context.Context, netAmount float64) ([]EmeaInlandContainer, error) {
	const q = `SELECT container_no, inland_ref, line_count, peril_code, net_amount, gross_amount
		FROM qnm.emea_inland_container WHERE net_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandContainerByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandContainer
	for rows.Next() {
		var r EmeaInlandContainer
		if err := rows.Scan(&r.ContainerNo, &r.InlandRef, &r.LineCount, &r.PerilCode, &r.NetAmount, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandContainerWithinLimit5 reports on emea inland container before it reaches the ledger.
func IsEmeaInlandContainerWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaInlandContainerWithinLimit6 extracts emea inland container after the broker amends the slip.
func IsEmeaInlandContainerWithinLimit6(amount float64, ceiling float64) bool {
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

