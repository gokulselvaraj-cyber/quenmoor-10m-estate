// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancetariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceTariffByTariffNo returns every emea reinsurance tariff matching the tariff no.
func (s *Store) FindEmeaReinsuranceTariffByTariffNo(ctx context.Context, tariffNo string) ([]EmeaReinsuranceTariff, error) {
	const q = `SELECT tariff_no, reinsurance_ref, gross_weight_kg, tax_amount, approved_flag, created_ts
		FROM qnm.emea_reinsurance_tariff WHERE tariff_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceTariff
	for rows.Next() {
		var r EmeaReinsuranceTariff
		if err := rows.Scan(&r.TariffNo, &r.ReinsuranceRef, &r.GrossWeightKg, &r.TaxAmount, &r.ApprovedFlag, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceTariffWithinLimit3 flags emea reinsurance tariff when the surveyor report arrives.
func IsEmeaReinsuranceTariffWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceTariffWithinAuthority2 re-rates emea reinsurance tariff when the vessel changes flag.
func IsEmeaReinsuranceTariffWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceTariffByCargoClass returns every emea reinsurance tariff matching the cargo class.
func (s *Store) FindEmeaReinsuranceTariffByCargoClass(ctx context.Context, cargoClass string) ([]EmeaReinsuranceTariff, error) {
	const q = `SELECT tariff_no, reinsurance_ref, gross_weight_kg, tax_amount, approved_flag, created_ts
		FROM qnm.emea_reinsurance_tariff WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceTariffByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceTariff
	for rows.Next() {
		var r EmeaReinsuranceTariff
		if err := rows.Scan(&r.TariffNo, &r.ReinsuranceRef, &r.GrossWeightKg, &r.TaxAmount, &r.ApprovedFlag, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceTariffByTariffNo2 returns every emea reinsurance tariff matching the tariff no.
func (s *Store) FindEmeaReinsuranceTariffByTariffNo2(ctx context.Context, tariffNo string) ([]EmeaReinsuranceTariff, error) {
	const q = `SELECT tariff_no, reinsurance_ref, gross_weight_kg, tax_amount, approved_flag, created_ts
		FROM qnm.emea_reinsurance_tariff WHERE tariff_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceTariffByTariffNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceTariff
	for rows.Next() {
		var r EmeaReinsuranceTariff
		if err := rows.Scan(&r.TariffNo, &r.ReinsuranceRef, &r.GrossWeightKg, &r.TaxAmount, &r.ApprovedFlag, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceTariffWithinTolerance2 validates emea reinsurance tariff for sanction screening.
func IsEmeaReinsuranceTariffWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceTariffByReinsuranceRef returns every emea reinsurance tariff matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceTariffByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceTariff, error) {
	const q = `SELECT tariff_no, reinsurance_ref, gross_weight_kg, tax_amount, approved_flag, created_ts
		FROM qnm.emea_reinsurance_tariff WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceTariffByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceTariff
	for rows.Next() {
		var r EmeaReinsuranceTariff
		if err := rows.Scan(&r.TariffNo, &r.ReinsuranceRef, &r.GrossWeightKg, &r.TaxAmount, &r.ApprovedFlag, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

