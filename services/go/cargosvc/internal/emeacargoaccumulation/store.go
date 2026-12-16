// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea cargo accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoAccumulationByAccumulationNo returns every emea cargo accumulation matching the accumulation no.
func (s *Store) FindEmeaCargoAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]EmeaCargoAccumulation, error) {
	const q = `SELECT accumulation_no, cargo_ref, lien_flag, priority, vessel_name, broker_ref
		FROM qnm.emea_cargo_accumulation WHERE accumulation_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoAccumulation
	for rows.Next() {
		var r EmeaCargoAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.CargoRef, &r.LienFlag, &r.Priority, &r.VesselName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoAccumulationWithinAuthority5 allocates emea cargo accumulation for sanction screening.
func IsEmeaCargoAccumulationWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaCargoAccumulationByBrokerRef returns every emea cargo accumulation matching the broker ref.
func (s *Store) FindEmeaCargoAccumulationByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaCargoAccumulation, error) {
	const q = `SELECT accumulation_no, cargo_ref, lien_flag, priority, vessel_name, broker_ref
		FROM qnm.emea_cargo_accumulation WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoAccumulationByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoAccumulation
	for rows.Next() {
		var r EmeaCargoAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.CargoRef, &r.LienFlag, &r.Priority, &r.VesselName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoAccumulationWithinAuthority6 posts emea cargo accumulation for the quarter-end accrual.
func IsEmeaCargoAccumulationWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAccumulationWithinLimit2 recalculates emea cargo accumulation when the surveyor report arrives.
func IsEmeaCargoAccumulationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAccumulationWithinTolerance2 validates emea cargo accumulation for the nightly close.
func IsEmeaCargoAccumulationWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoAccumulationByCreatedTs returns every emea cargo accumulation matching the created ts.
func (s *Store) FindEmeaCargoAccumulationByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaCargoAccumulation, error) {
	const q = `SELECT accumulation_no, cargo_ref, lien_flag, priority, vessel_name, broker_ref
		FROM qnm.emea_cargo_accumulation WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoAccumulationByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoAccumulation
	for rows.Next() {
		var r EmeaCargoAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.CargoRef, &r.LienFlag, &r.Priority, &r.VesselName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoAccumulationWithinLimit3 extracts emea cargo accumulation after the broker amends the slip.
func IsEmeaCargoAccumulationWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

