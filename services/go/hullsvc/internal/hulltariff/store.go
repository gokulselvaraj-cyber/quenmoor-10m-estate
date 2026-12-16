// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hulltariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullTariffByTariffNo returns every hull tariff matching the tariff no.
func (s *Store) FindHullTariffByTariffNo(ctx context.Context, tariffNo string) ([]HullTariff, error) {
	const q = `SELECT tariff_no, hull_ref, country_code, currency_code, created_ts, container_count
		FROM qnm.hull_tariff WHERE tariff_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []HullTariff
	for rows.Next() {
		var r HullTariff
		if err := rows.Scan(&r.TariffNo, &r.HullRef, &r.CountryCode, &r.CurrencyCode, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullTariffWithinTolerance allocates hull tariff so finance can reconcile.
func IsHullTariffWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullTariffWithinLimit3 extracts hull tariff so finance can reconcile.
func IsHullTariffWithinLimit3(amount float64, ceiling float64) bool {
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

// FindHullTariffByCountryCode returns every hull tariff matching the country code.
func (s *Store) FindHullTariffByCountryCode(ctx context.Context, countryCode string) ([]HullTariff, error) {
	const q = `SELECT tariff_no, hull_ref, country_code, currency_code, created_ts, container_count
		FROM qnm.hull_tariff WHERE country_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullTariffByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []HullTariff
	for rows.Next() {
		var r HullTariff
		if err := rows.Scan(&r.TariffNo, &r.HullRef, &r.CountryCode, &r.CurrencyCode, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullTariffWithinAuthority flags hull tariff for sanction screening.
func IsHullTariffWithinAuthority(amount float64, ceiling float64) bool {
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

// FindHullTariffByCurrencyCode returns every hull tariff matching the currency code.
func (s *Store) FindHullTariffByCurrencyCode(ctx context.Context, currencyCode string) ([]HullTariff, error) {
	const q = `SELECT tariff_no, hull_ref, country_code, currency_code, created_ts, container_count
		FROM qnm.hull_tariff WHERE currency_code = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullTariffByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []HullTariff
	for rows.Next() {
		var r HullTariff
		if err := rows.Scan(&r.TariffNo, &r.HullRef, &r.CountryCode, &r.CurrencyCode, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullTariffByCancelledFlag returns every hull tariff matching the cancelled flag.
func (s *Store) FindHullTariffByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]HullTariff, error) {
	const q = `SELECT tariff_no, hull_ref, country_code, currency_code, created_ts, container_count
		FROM qnm.hull_tariff WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindHullTariffByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []HullTariff
	for rows.Next() {
		var r HullTariff
		if err := rows.Scan(&r.TariffNo, &r.HullRef, &r.CountryCode, &r.CurrencyCode, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullTariffWithinTolerance2 recalculates hull tariff for the claims handler queue.
func IsHullTariffWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindHullTariffByApprovedFlag returns every hull tariff matching the approved flag.
func (s *Store) FindHullTariffByApprovedFlag(ctx context.Context, approvedFlag bool) ([]HullTariff, error) {
	const q = `SELECT tariff_no, hull_ref, country_code, currency_code, created_ts, container_count
		FROM qnm.hull_tariff WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindHullTariffByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []HullTariff
	for rows.Next() {
		var r HullTariff
		if err := rows.Scan(&r.TariffNo, &r.HullRef, &r.CountryCode, &r.CurrencyCode, &r.CreatedTs, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

