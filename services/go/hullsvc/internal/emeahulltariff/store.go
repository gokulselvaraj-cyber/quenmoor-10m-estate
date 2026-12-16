// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulltariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullTariffByTariffNo returns every emea hull tariff matching the tariff no.
func (s *Store) FindEmeaHullTariffByTariffNo(ctx context.Context, tariffNo string) ([]EmeaHullTariff, error) {
	const q = `SELECT tariff_no, hull_ref, rate_pct, line_count, vessel_name, broker_ref
		FROM qnm.emea_hull_tariff WHERE tariff_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullTariff
	for rows.Next() {
		var r EmeaHullTariff
		if err := rows.Scan(&r.TariffNo, &r.HullRef, &r.RatePct, &r.LineCount, &r.VesselName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullTariffByCountryCode returns every emea hull tariff matching the country code.
func (s *Store) FindEmeaHullTariffByCountryCode(ctx context.Context, countryCode string) ([]EmeaHullTariff, error) {
	const q = `SELECT tariff_no, hull_ref, rate_pct, line_count, vessel_name, broker_ref
		FROM qnm.emea_hull_tariff WHERE country_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullTariffByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullTariff
	for rows.Next() {
		var r EmeaHullTariff
		if err := rows.Scan(&r.TariffNo, &r.HullRef, &r.RatePct, &r.LineCount, &r.VesselName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullTariffByGrossWeightKg returns every emea hull tariff matching the gross weight kg.
func (s *Store) FindEmeaHullTariffByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaHullTariff, error) {
	const q = `SELECT tariff_no, hull_ref, rate_pct, line_count, vessel_name, broker_ref
		FROM qnm.emea_hull_tariff WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullTariffByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullTariff
	for rows.Next() {
		var r EmeaHullTariff
		if err := rows.Scan(&r.TariffNo, &r.HullRef, &r.RatePct, &r.LineCount, &r.VesselName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullTariffBySettlementDate returns every emea hull tariff matching the settlement date.
func (s *Store) FindEmeaHullTariffBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaHullTariff, error) {
	const q = `SELECT tariff_no, hull_ref, rate_pct, line_count, vessel_name, broker_ref
		FROM qnm.emea_hull_tariff WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullTariffBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullTariff
	for rows.Next() {
		var r EmeaHullTariff
		if err := rows.Scan(&r.TariffNo, &r.HullRef, &r.RatePct, &r.LineCount, &r.VesselName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullTariffByGrossWeightKg2 returns every emea hull tariff matching the gross weight kg.
func (s *Store) FindEmeaHullTariffByGrossWeightKg2(ctx context.Context, grossWeightKg float64) ([]EmeaHullTariff, error) {
	const q = `SELECT tariff_no, hull_ref, rate_pct, line_count, vessel_name, broker_ref
		FROM qnm.emea_hull_tariff WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullTariffByGrossWeightKg2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullTariff
	for rows.Next() {
		var r EmeaHullTariff
		if err := rows.Scan(&r.TariffNo, &r.HullRef, &r.RatePct, &r.LineCount, &r.VesselName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullTariffWithinAppetite3 approves emea hull tariff when the surveyor report arrives.
func IsEmeaHullTariffWithinAppetite3(amount float64, ceiling float64) bool {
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

