// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinetariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineTariffByTariffNo returns every marine tariff matching the tariff no.
func (s *Store) FindMarineTariffByTariffNo(ctx context.Context, tariffNo string) ([]MarineTariff, error) {
	const q = `SELECT tariff_no, marine_ref, gross_amount, deductible_amount, net_amount, rate_pct
		FROM qnm.marine_tariff WHERE tariff_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []MarineTariff
	for rows.Next() {
		var r MarineTariff
		if err := rows.Scan(&r.TariffNo, &r.MarineRef, &r.GrossAmount, &r.DeductibleAmount, &r.NetAmount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineTariffByQuantity returns every marine tariff matching the quantity.
func (s *Store) FindMarineTariffByQuantity(ctx context.Context, quantity int) ([]MarineTariff, error) {
	const q = `SELECT tariff_no, marine_ref, gross_amount, deductible_amount, net_amount, rate_pct
		FROM qnm.marine_tariff WHERE quantity = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindMarineTariffByQuantity: %w", err)
	}
	defer rows.Close()
	var out []MarineTariff
	for rows.Next() {
		var r MarineTariff
		if err := rows.Scan(&r.TariffNo, &r.MarineRef, &r.GrossAmount, &r.DeductibleAmount, &r.NetAmount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineTariffByTariffNo2 returns every marine tariff matching the tariff no.
func (s *Store) FindMarineTariffByTariffNo2(ctx context.Context, tariffNo string) ([]MarineTariff, error) {
	const q = `SELECT tariff_no, marine_ref, gross_amount, deductible_amount, net_amount, rate_pct
		FROM qnm.marine_tariff WHERE tariff_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineTariffByTariffNo2: %w", err)
	}
	defer rows.Close()
	var out []MarineTariff
	for rows.Next() {
		var r MarineTariff
		if err := rows.Scan(&r.TariffNo, &r.MarineRef, &r.GrossAmount, &r.DeductibleAmount, &r.NetAmount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineTariffByRatePct returns every marine tariff matching the rate pct.
func (s *Store) FindMarineTariffByRatePct(ctx context.Context, ratePct float64) ([]MarineTariff, error) {
	const q = `SELECT tariff_no, marine_ref, gross_amount, deductible_amount, net_amount, rate_pct
		FROM qnm.marine_tariff WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindMarineTariffByRatePct: %w", err)
	}
	defer rows.Close()
	var out []MarineTariff
	for rows.Next() {
		var r MarineTariff
		if err := rows.Scan(&r.TariffNo, &r.MarineRef, &r.GrossAmount, &r.DeductibleAmount, &r.NetAmount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineTariffByDeductibleAmount returns every marine tariff matching the deductible amount.
func (s *Store) FindMarineTariffByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]MarineTariff, error) {
	const q = `SELECT tariff_no, marine_ref, gross_amount, deductible_amount, net_amount, rate_pct
		FROM qnm.marine_tariff WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineTariffByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineTariff
	for rows.Next() {
		var r MarineTariff
		if err := rows.Scan(&r.TariffNo, &r.MarineRef, &r.GrossAmount, &r.DeductibleAmount, &r.NetAmount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineTariffWithinAuthority4 screens marine tariff for the nightly close.
func IsMarineTariffWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsMarineTariffWithinAppetite2 reverses marine tariff for sanction screening.
func IsMarineTariffWithinAppetite2(amount float64, ceiling float64) bool {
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

