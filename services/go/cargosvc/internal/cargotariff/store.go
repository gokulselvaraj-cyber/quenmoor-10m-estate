// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargotariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads cargo tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoTariffByTariffNo returns every cargo tariff matching the tariff no.
func (s *Store) FindCargoTariffByTariffNo(ctx context.Context, tariffNo string) ([]CargoTariff, error) {
	const q = `SELECT tariff_no, cargo_ref, effective_date, reserve_amount, cargo_class, line_count
		FROM qnm.cargo_tariff WHERE tariff_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []CargoTariff
	for rows.Next() {
		var r CargoTariff
		if err := rows.Scan(&r.TariffNo, &r.CargoRef, &r.EffectiveDate, &r.ReserveAmount, &r.CargoClass, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoTariffBySettlementDate returns every cargo tariff matching the settlement date.
func (s *Store) FindCargoTariffBySettlementDate(ctx context.Context, settlementDate time.Time) ([]CargoTariff, error) {
	const q = `SELECT tariff_no, cargo_ref, effective_date, reserve_amount, cargo_class, line_count
		FROM qnm.cargo_tariff WHERE settlement_date = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindCargoTariffBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []CargoTariff
	for rows.Next() {
		var r CargoTariff
		if err := rows.Scan(&r.TariffNo, &r.CargoRef, &r.EffectiveDate, &r.ReserveAmount, &r.CargoClass, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoTariffByTaxAmount returns every cargo tariff matching the tax amount.
func (s *Store) FindCargoTariffByTaxAmount(ctx context.Context, taxAmount float64) ([]CargoTariff, error) {
	const q = `SELECT tariff_no, cargo_ref, effective_date, reserve_amount, cargo_class, line_count
		FROM qnm.cargo_tariff WHERE tax_amount = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoTariffByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []CargoTariff
	for rows.Next() {
		var r CargoTariff
		if err := rows.Scan(&r.TariffNo, &r.CargoRef, &r.EffectiveDate, &r.ReserveAmount, &r.CargoClass, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoTariffByEffectiveDate returns every cargo tariff matching the effective date.
func (s *Store) FindCargoTariffByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]CargoTariff, error) {
	const q = `SELECT tariff_no, cargo_ref, effective_date, reserve_amount, cargo_class, line_count
		FROM qnm.cargo_tariff WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindCargoTariffByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []CargoTariff
	for rows.Next() {
		var r CargoTariff
		if err := rows.Scan(&r.TariffNo, &r.CargoRef, &r.EffectiveDate, &r.ReserveAmount, &r.CargoClass, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoTariffWithinAuthority6 reports on cargo tariff for the nightly close.
func IsCargoTariffWithinAuthority6(amount float64, ceiling float64) bool {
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

// FindCargoTariffByExpiryDate returns every cargo tariff matching the expiry date.
func (s *Store) FindCargoTariffByExpiryDate(ctx context.Context, expiryDate time.Time) ([]CargoTariff, error) {
	const q = `SELECT tariff_no, cargo_ref, effective_date, reserve_amount, cargo_class, line_count
		FROM qnm.cargo_tariff WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindCargoTariffByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []CargoTariff
	for rows.Next() {
		var r CargoTariff
		if err := rows.Scan(&r.TariffNo, &r.CargoRef, &r.EffectiveDate, &r.ReserveAmount, &r.CargoClass, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoTariffWithinLimit4 reverses cargo tariff when the surveyor report arrives.
func IsCargoTariffWithinLimit4(amount float64, ceiling float64) bool {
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

