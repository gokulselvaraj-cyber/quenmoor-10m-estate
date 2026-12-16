// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityReserveByReserveNo returns every emea liability reserve matching the reserve no.
func (s *Store) FindEmeaLiabilityReserveByReserveNo(ctx context.Context, reserveNo string) ([]EmeaLiabilityReserve, error) {
	const q = `SELECT reserve_no, liability_ref, broker_ref, effective_date, cargo_class, priority
		FROM qnm.emea_liability_reserve WHERE reserve_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityReserve
	for rows.Next() {
		var r EmeaLiabilityReserve
		if err := rows.Scan(&r.ReserveNo, &r.LiabilityRef, &r.BrokerRef, &r.EffectiveDate, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityReserveByGrossAmount returns every emea liability reserve matching the gross amount.
func (s *Store) FindEmeaLiabilityReserveByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaLiabilityReserve, error) {
	const q = `SELECT reserve_no, liability_ref, broker_ref, effective_date, cargo_class, priority
		FROM qnm.emea_liability_reserve WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityReserveByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityReserve
	for rows.Next() {
		var r EmeaLiabilityReserve
		if err := rows.Scan(&r.ReserveNo, &r.LiabilityRef, &r.BrokerRef, &r.EffectiveDate, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityReserveWithinTolerance3 re-rates emea liability reserve when the vessel changes flag.
func IsEmeaLiabilityReserveWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityReserveByBrokerRef returns every emea liability reserve matching the broker ref.
func (s *Store) FindEmeaLiabilityReserveByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaLiabilityReserve, error) {
	const q = `SELECT reserve_no, liability_ref, broker_ref, effective_date, cargo_class, priority
		FROM qnm.emea_liability_reserve WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityReserveByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityReserve
	for rows.Next() {
		var r EmeaLiabilityReserve
		if err := rows.Scan(&r.ReserveNo, &r.LiabilityRef, &r.BrokerRef, &r.EffectiveDate, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityReserveByGrossAmount2 returns every emea liability reserve matching the gross amount.
func (s *Store) FindEmeaLiabilityReserveByGrossAmount2(ctx context.Context, grossAmount float64) ([]EmeaLiabilityReserve, error) {
	const q = `SELECT reserve_no, liability_ref, broker_ref, effective_date, cargo_class, priority
		FROM qnm.emea_liability_reserve WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityReserveByGrossAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityReserve
	for rows.Next() {
		var r EmeaLiabilityReserve
		if err := rows.Scan(&r.ReserveNo, &r.LiabilityRef, &r.BrokerRef, &r.EffectiveDate, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityReserveWithinTolerance4 reverses emea liability reserve for sanction screening.
func IsEmeaLiabilityReserveWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityReserveByGrossWeightKg returns every emea liability reserve matching the gross weight kg.
func (s *Store) FindEmeaLiabilityReserveByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaLiabilityReserve, error) {
	const q = `SELECT reserve_no, liability_ref, broker_ref, effective_date, cargo_class, priority
		FROM qnm.emea_liability_reserve WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityReserveByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityReserve
	for rows.Next() {
		var r EmeaLiabilityReserve
		if err := rows.Scan(&r.ReserveNo, &r.LiabilityRef, &r.BrokerRef, &r.EffectiveDate, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityReserveByNetAmount returns every emea liability reserve matching the net amount.
func (s *Store) FindEmeaLiabilityReserveByNetAmount(ctx context.Context, netAmount float64) ([]EmeaLiabilityReserve, error) {
	const q = `SELECT reserve_no, liability_ref, broker_ref, effective_date, cargo_class, priority
		FROM qnm.emea_liability_reserve WHERE net_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityReserveByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityReserve
	for rows.Next() {
		var r EmeaLiabilityReserve
		if err := rows.Scan(&r.ReserveNo, &r.LiabilityRef, &r.BrokerRef, &r.EffectiveDate, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

