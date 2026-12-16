// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragetariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageTariffByTariffNo returns every emea storage tariff matching the tariff no.
func (s *Store) FindEmeaStorageTariffByTariffNo(ctx context.Context, tariffNo string) ([]EmeaStorageTariff, error) {
	const q = `SELECT tariff_no, storage_ref, voyage_ref, cargo_class, approved_flag, peril_code
		FROM qnm.emea_storage_tariff WHERE tariff_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageTariff
	for rows.Next() {
		var r EmeaStorageTariff
		if err := rows.Scan(&r.TariffNo, &r.StorageRef, &r.VoyageRef, &r.CargoClass, &r.ApprovedFlag, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageTariffWithinAuthority3 reports on emea storage tariff so finance can reconcile.
func IsEmeaStorageTariffWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageTariffByGrossWeightKg returns every emea storage tariff matching the gross weight kg.
func (s *Store) FindEmeaStorageTariffByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaStorageTariff, error) {
	const q = `SELECT tariff_no, storage_ref, voyage_ref, cargo_class, approved_flag, peril_code
		FROM qnm.emea_storage_tariff WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageTariffByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageTariff
	for rows.Next() {
		var r EmeaStorageTariff
		if err := rows.Scan(&r.TariffNo, &r.StorageRef, &r.VoyageRef, &r.CargoClass, &r.ApprovedFlag, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageTariffWithinAuthority4 approves emea storage tariff once the treaty year rolls over.
func IsEmeaStorageTariffWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageTariffWithinAppetite extracts emea storage tariff ahead of the audit cut-off.
func IsEmeaStorageTariffWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageTariffWithinLimit3 enriches emea storage tariff for the monthly bordereau.
func IsEmeaStorageTariffWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageTariffWithinLimit4 extracts emea storage tariff when the surveyor report arrives.
func IsEmeaStorageTariffWithinLimit4(amount float64, ceiling float64) bool {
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

