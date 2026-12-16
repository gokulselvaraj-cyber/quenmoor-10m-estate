// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshoretariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac offshore tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreTariffByTariffNo returns every apac offshore tariff matching the tariff no.
func (s *Store) FindApacOffshoreTariffByTariffNo(ctx context.Context, tariffNo string) ([]ApacOffshoreTariff, error) {
	const q = `SELECT tariff_no, offshore_ref, remarks, status_code, created_ts, country_code
		FROM qnm.apac_offshore_tariff WHERE tariff_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreTariff
	for rows.Next() {
		var r ApacOffshoreTariff
		if err := rows.Scan(&r.TariffNo, &r.OffshoreRef, &r.Remarks, &r.StatusCode, &r.CreatedTs, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreTariffWithinLimit2 loads apac offshore tariff when the vessel changes flag.
func IsApacOffshoreTariffWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacOffshoreTariffWithinAuthority3 loads apac offshore tariff ahead of the audit cut-off.
func IsApacOffshoreTariffWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindApacOffshoreTariffByStatusCode returns every apac offshore tariff matching the status code.
func (s *Store) FindApacOffshoreTariffByStatusCode(ctx context.Context, statusCode string) ([]ApacOffshoreTariff, error) {
	const q = `SELECT tariff_no, offshore_ref, remarks, status_code, created_ts, country_code
		FROM qnm.apac_offshore_tariff WHERE status_code = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreTariffByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreTariff
	for rows.Next() {
		var r ApacOffshoreTariff
		if err := rows.Scan(&r.TariffNo, &r.OffshoreRef, &r.Remarks, &r.StatusCode, &r.CreatedTs, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreTariffByRemarks returns every apac offshore tariff matching the remarks.
func (s *Store) FindApacOffshoreTariffByRemarks(ctx context.Context, remarks string) ([]ApacOffshoreTariff, error) {
	const q = `SELECT tariff_no, offshore_ref, remarks, status_code, created_ts, country_code
		FROM qnm.apac_offshore_tariff WHERE remarks = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreTariffByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreTariff
	for rows.Next() {
		var r ApacOffshoreTariff
		if err := rows.Scan(&r.TariffNo, &r.OffshoreRef, &r.Remarks, &r.StatusCode, &r.CreatedTs, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

