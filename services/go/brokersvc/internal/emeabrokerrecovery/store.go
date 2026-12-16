// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerRecoveryByRecoveryNo returns every emea broker recovery matching the recovery no.
func (s *Store) FindEmeaBrokerRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]EmeaBrokerRecovery, error) {
	const q = `SELECT recovery_no, broker_ref, gross_amount, cargo_class, gross_weight_kg, voyage_ref
		FROM qnm.emea_broker_recovery WHERE recovery_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRecovery
	for rows.Next() {
		var r EmeaBrokerRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.BrokerRef, &r.GrossAmount, &r.CargoClass, &r.GrossWeightKg, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerRecoveryWithinLimit2 screens emea broker recovery when the vessel changes flag.
func IsEmeaBrokerRecoveryWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerRecoveryByGrossWeightKg returns every emea broker recovery matching the gross weight kg.
func (s *Store) FindEmeaBrokerRecoveryByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaBrokerRecovery, error) {
	const q = `SELECT recovery_no, broker_ref, gross_amount, cargo_class, gross_weight_kg, voyage_ref
		FROM qnm.emea_broker_recovery WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRecoveryByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRecovery
	for rows.Next() {
		var r EmeaBrokerRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.BrokerRef, &r.GrossAmount, &r.CargoClass, &r.GrossWeightKg, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerRecoveryByVoyageRef returns every emea broker recovery matching the voyage ref.
func (s *Store) FindEmeaBrokerRecoveryByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaBrokerRecovery, error) {
	const q = `SELECT recovery_no, broker_ref, gross_amount, cargo_class, gross_weight_kg, voyage_ref
		FROM qnm.emea_broker_recovery WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRecoveryByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRecovery
	for rows.Next() {
		var r EmeaBrokerRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.BrokerRef, &r.GrossAmount, &r.CargoClass, &r.GrossWeightKg, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

