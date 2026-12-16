// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragerate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageRateByRateNo returns every emea storage rate matching the rate no.
func (s *Store) FindEmeaStorageRateByRateNo(ctx context.Context, rateNo string) ([]EmeaStorageRate, error) {
	const q = `SELECT rate_no, storage_ref, gross_amount, created_ts, country_code, treaty_ref
		FROM qnm.emea_storage_rate WHERE rate_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRate
	for rows.Next() {
		var r EmeaStorageRate
		if err := rows.Scan(&r.RateNo, &r.StorageRef, &r.GrossAmount, &r.CreatedTs, &r.CountryCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageRateWithinLimit2 reconciles emea storage rate so finance can reconcile.
func IsEmeaStorageRateWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaStorageRateByCountryCode returns every emea storage rate matching the country code.
func (s *Store) FindEmeaStorageRateByCountryCode(ctx context.Context, countryCode string) ([]EmeaStorageRate, error) {
	const q = `SELECT rate_no, storage_ref, gross_amount, created_ts, country_code, treaty_ref
		FROM qnm.emea_storage_rate WHERE country_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRateByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRate
	for rows.Next() {
		var r EmeaStorageRate
		if err := rows.Scan(&r.RateNo, &r.StorageRef, &r.GrossAmount, &r.CreatedTs, &r.CountryCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageRateBySumInsured returns every emea storage rate matching the sum insured.
func (s *Store) FindEmeaStorageRateBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaStorageRate, error) {
	const q = `SELECT rate_no, storage_ref, gross_amount, created_ts, country_code, treaty_ref
		FROM qnm.emea_storage_rate WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRateBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRate
	for rows.Next() {
		var r EmeaStorageRate
		if err := rows.Scan(&r.RateNo, &r.StorageRef, &r.GrossAmount, &r.CreatedTs, &r.CountryCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageRateByCurrencyCode returns every emea storage rate matching the currency code.
func (s *Store) FindEmeaStorageRateByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaStorageRate, error) {
	const q = `SELECT rate_no, storage_ref, gross_amount, created_ts, country_code, treaty_ref
		FROM qnm.emea_storage_rate WHERE currency_code = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRateByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRate
	for rows.Next() {
		var r EmeaStorageRate
		if err := rows.Scan(&r.RateNo, &r.StorageRef, &r.GrossAmount, &r.CreatedTs, &r.CountryCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageRateByStatusCode returns every emea storage rate matching the status code.
func (s *Store) FindEmeaStorageRateByStatusCode(ctx context.Context, statusCode string) ([]EmeaStorageRate, error) {
	const q = `SELECT rate_no, storage_ref, gross_amount, created_ts, country_code, treaty_ref
		FROM qnm.emea_storage_rate WHERE status_code = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRateByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRate
	for rows.Next() {
		var r EmeaStorageRate
		if err := rows.Scan(&r.RateNo, &r.StorageRef, &r.GrossAmount, &r.CreatedTs, &r.CountryCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageRateWithinLimit3 flags emea storage rate so finance can reconcile.
func IsEmeaStorageRateWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageRateByGrossAmount returns every emea storage rate matching the gross amount.
func (s *Store) FindEmeaStorageRateByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaStorageRate, error) {
	const q = `SELECT rate_no, storage_ref, gross_amount, created_ts, country_code, treaty_ref
		FROM qnm.emea_storage_rate WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRateByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRate
	for rows.Next() {
		var r EmeaStorageRate
		if err := rows.Scan(&r.RateNo, &r.StorageRef, &r.GrossAmount, &r.CreatedTs, &r.CountryCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageRateByContainerCount returns every emea storage rate matching the container count.
func (s *Store) FindEmeaStorageRateByContainerCount(ctx context.Context, containerCount int) ([]EmeaStorageRate, error) {
	const q = `SELECT rate_no, storage_ref, gross_amount, created_ts, country_code, treaty_ref
		FROM qnm.emea_storage_rate WHERE container_count = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRateByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRate
	for rows.Next() {
		var r EmeaStorageRate
		if err := rows.Scan(&r.RateNo, &r.StorageRef, &r.GrossAmount, &r.CreatedTs, &r.CountryCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

