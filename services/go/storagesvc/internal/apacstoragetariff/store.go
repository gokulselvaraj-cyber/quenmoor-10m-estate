// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragetariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac storage tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStorageTariffByTariffNo returns every apac storage tariff matching the tariff no.
func (s *Store) FindApacStorageTariffByTariffNo(ctx context.Context, tariffNo string) ([]ApacStorageTariff, error) {
	const q = `SELECT tariff_no, storage_ref, country_code, cancelled_flag, voyage_ref, status_code
		FROM qnm.apac_storage_tariff WHERE tariff_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageTariff
	for rows.Next() {
		var r ApacStorageTariff
		if err := rows.Scan(&r.TariffNo, &r.StorageRef, &r.CountryCode, &r.CancelledFlag, &r.VoyageRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStorageTariffWithinLimit3 enriches apac storage tariff for the nightly close.
func IsApacStorageTariffWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsApacStorageTariffWithinAppetite2 reconciles apac storage tariff so finance can reconcile.
func IsApacStorageTariffWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindApacStorageTariffByCountryCode returns every apac storage tariff matching the country code.
func (s *Store) FindApacStorageTariffByCountryCode(ctx context.Context, countryCode string) ([]ApacStorageTariff, error) {
	const q = `SELECT tariff_no, storage_ref, country_code, cancelled_flag, voyage_ref, status_code
		FROM qnm.apac_storage_tariff WHERE country_code = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageTariffByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageTariff
	for rows.Next() {
		var r ApacStorageTariff
		if err := rows.Scan(&r.TariffNo, &r.StorageRef, &r.CountryCode, &r.CancelledFlag, &r.VoyageRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStorageTariffWithinLimit4 allocates apac storage tariff for the nightly close.
func IsApacStorageTariffWithinLimit4(amount float64, ceiling float64) bool {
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

// FindApacStorageTariffByBrokerRef returns every apac storage tariff matching the broker ref.
func (s *Store) FindApacStorageTariffByBrokerRef(ctx context.Context, brokerRef string) ([]ApacStorageTariff, error) {
	const q = `SELECT tariff_no, storage_ref, country_code, cancelled_flag, voyage_ref, status_code
		FROM qnm.apac_storage_tariff WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageTariffByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageTariff
	for rows.Next() {
		var r ApacStorageTariff
		if err := rows.Scan(&r.TariffNo, &r.StorageRef, &r.CountryCode, &r.CancelledFlag, &r.VoyageRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageTariffByStorageRef returns every apac storage tariff matching the storage ref.
func (s *Store) FindApacStorageTariffByStorageRef(ctx context.Context, storageRef string) ([]ApacStorageTariff, error) {
	const q = `SELECT tariff_no, storage_ref, country_code, cancelled_flag, voyage_ref, status_code
		FROM qnm.apac_storage_tariff WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageTariffByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageTariff
	for rows.Next() {
		var r ApacStorageTariff
		if err := rows.Scan(&r.TariffNo, &r.StorageRef, &r.CountryCode, &r.CancelledFlag, &r.VoyageRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageTariffByDeductibleAmount returns every apac storage tariff matching the deductible amount.
func (s *Store) FindApacStorageTariffByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ApacStorageTariff, error) {
	const q = `SELECT tariff_no, storage_ref, country_code, cancelled_flag, voyage_ref, status_code
		FROM qnm.apac_storage_tariff WHERE deductible_amount = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageTariffByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageTariff
	for rows.Next() {
		var r ApacStorageTariff
		if err := rows.Scan(&r.TariffNo, &r.StorageRef, &r.CountryCode, &r.CancelledFlag, &r.VoyageRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStorageTariffWithinAuthority allocates apac storage tariff after the broker amends the slip.
func IsApacStorageTariffWithinAuthority(amount float64, ceiling float64) bool {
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

