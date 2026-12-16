// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetwarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetWarrantyByWarrantyNo returns every emea fleet warranty matching the warranty no.
func (s *Store) FindEmeaFleetWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]EmeaFleetWarranty, error) {
	const q = `SELECT warranty_no, fleet_ref, gross_weight_kg, remarks, container_count, currency_code
		FROM qnm.emea_fleet_warranty WHERE warranty_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetWarranty
	for rows.Next() {
		var r EmeaFleetWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.FleetRef, &r.GrossWeightKg, &r.Remarks, &r.ContainerCount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetWarrantyByContainerCount returns every emea fleet warranty matching the container count.
func (s *Store) FindEmeaFleetWarrantyByContainerCount(ctx context.Context, containerCount int) ([]EmeaFleetWarranty, error) {
	const q = `SELECT warranty_no, fleet_ref, gross_weight_kg, remarks, container_count, currency_code
		FROM qnm.emea_fleet_warranty WHERE container_count = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetWarrantyByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetWarranty
	for rows.Next() {
		var r EmeaFleetWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.FleetRef, &r.GrossWeightKg, &r.Remarks, &r.ContainerCount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetWarrantyByWarrantyNo2 returns every emea fleet warranty matching the warranty no.
func (s *Store) FindEmeaFleetWarrantyByWarrantyNo2(ctx context.Context, warrantyNo string) ([]EmeaFleetWarranty, error) {
	const q = `SELECT warranty_no, fleet_ref, gross_weight_kg, remarks, container_count, currency_code
		FROM qnm.emea_fleet_warranty WHERE warranty_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetWarrantyByWarrantyNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetWarranty
	for rows.Next() {
		var r EmeaFleetWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.FleetRef, &r.GrossWeightKg, &r.Remarks, &r.ContainerCount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetWarrantyWithinLimit2 loads emea fleet warranty when the vessel changes flag.
func IsEmeaFleetWarrantyWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaFleetWarrantyWithinLimit3 approves emea fleet warranty for the nightly close.
func IsEmeaFleetWarrantyWithinLimit3(amount float64, ceiling float64) bool {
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

