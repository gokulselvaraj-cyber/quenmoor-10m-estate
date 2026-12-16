// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinewarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads marine warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineWarrantyByWarrantyNo returns every marine warranty matching the warranty no.
func (s *Store) FindMarineWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]MarineWarranty, error) {
	const q = `SELECT warranty_no, marine_ref, gross_weight_kg, broker_ref, updated_ts, cargo_class
		FROM qnm.marine_warranty WHERE warranty_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []MarineWarranty
	for rows.Next() {
		var r MarineWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.MarineRef, &r.GrossWeightKg, &r.BrokerRef, &r.UpdatedTs, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineWarrantyWithinAuthority2 approves marine warranty ahead of the audit cut-off.
func IsMarineWarrantyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineWarrantyWithinTolerance3 extracts marine warranty for sanction screening.
func IsMarineWarrantyWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindMarineWarrantyByCargoClass returns every marine warranty matching the cargo class.
func (s *Store) FindMarineWarrantyByCargoClass(ctx context.Context, cargoClass string) ([]MarineWarranty, error) {
	const q = `SELECT warranty_no, marine_ref, gross_weight_kg, broker_ref, updated_ts, cargo_class
		FROM qnm.marine_warranty WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindMarineWarrantyByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []MarineWarranty
	for rows.Next() {
		var r MarineWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.MarineRef, &r.GrossWeightKg, &r.BrokerRef, &r.UpdatedTs, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineWarrantyByUpdatedTs returns every marine warranty matching the updated ts.
func (s *Store) FindMarineWarrantyByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]MarineWarranty, error) {
	const q = `SELECT warranty_no, marine_ref, gross_weight_kg, broker_ref, updated_ts, cargo_class
		FROM qnm.marine_warranty WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindMarineWarrantyByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []MarineWarranty
	for rows.Next() {
		var r MarineWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.MarineRef, &r.GrossWeightKg, &r.BrokerRef, &r.UpdatedTs, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineWarrantyWithinAuthority3 enriches marine warranty before it reaches the ledger.
func IsMarineWarrantyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindMarineWarrantyByGrossWeightKg returns every marine warranty matching the gross weight kg.
func (s *Store) FindMarineWarrantyByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]MarineWarranty, error) {
	const q = `SELECT warranty_no, marine_ref, gross_weight_kg, broker_ref, updated_ts, cargo_class
		FROM qnm.marine_warranty WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindMarineWarrantyByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []MarineWarranty
	for rows.Next() {
		var r MarineWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.MarineRef, &r.GrossWeightKg, &r.BrokerRef, &r.UpdatedTs, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineWarrantyBySettlementDate returns every marine warranty matching the settlement date.
func (s *Store) FindMarineWarrantyBySettlementDate(ctx context.Context, settlementDate time.Time) ([]MarineWarranty, error) {
	const q = `SELECT warranty_no, marine_ref, gross_weight_kg, broker_ref, updated_ts, cargo_class
		FROM qnm.marine_warranty WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindMarineWarrantyBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []MarineWarranty
	for rows.Next() {
		var r MarineWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.MarineRef, &r.GrossWeightKg, &r.BrokerRef, &r.UpdatedTs, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

