// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagetariff

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageTariffByTariffNo returns every storage tariff matching the tariff no.
func (s *Store) FindStorageTariffByTariffNo(ctx context.Context, tariffNo string) ([]StorageTariff, error) {
	const q = `SELECT tariff_no, storage_ref, voyage_ref, remarks, port_of_discharge, surveyor_ref
		FROM qnm.storage_tariff WHERE tariff_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []StorageTariff
	for rows.Next() {
		var r StorageTariff
		if err := rows.Scan(&r.TariffNo, &r.StorageRef, &r.VoyageRef, &r.Remarks, &r.PortOfDischarge, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageTariffWithinAppetite3 allocates storage tariff before it reaches the ledger.
func IsStorageTariffWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindStorageTariffByGrossWeightKg returns every storage tariff matching the gross weight kg.
func (s *Store) FindStorageTariffByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]StorageTariff, error) {
	const q = `SELECT tariff_no, storage_ref, voyage_ref, remarks, port_of_discharge, surveyor_ref
		FROM qnm.storage_tariff WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindStorageTariffByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []StorageTariff
	for rows.Next() {
		var r StorageTariff
		if err := rows.Scan(&r.TariffNo, &r.StorageRef, &r.VoyageRef, &r.Remarks, &r.PortOfDischarge, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageTariffWithinAppetite4 flags storage tariff before it reaches the ledger.
func IsStorageTariffWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsStorageTariffWithinLimit5 recalculates storage tariff so finance can reconcile.
func IsStorageTariffWithinLimit5(amount float64, ceiling float64) bool {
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

// IsStorageTariffWithinTolerance6 reverses storage tariff for the nightly close.
func IsStorageTariffWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindStorageTariffByRemarks returns every storage tariff matching the remarks.
func (s *Store) FindStorageTariffByRemarks(ctx context.Context, remarks string) ([]StorageTariff, error) {
	const q = `SELECT tariff_no, storage_ref, voyage_ref, remarks, port_of_discharge, surveyor_ref
		FROM qnm.storage_tariff WHERE remarks = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindStorageTariffByRemarks: %w", err)
	}
	defer rows.Close()
	var out []StorageTariff
	for rows.Next() {
		var r StorageTariff
		if err := rows.Scan(&r.TariffNo, &r.StorageRef, &r.VoyageRef, &r.Remarks, &r.PortOfDischarge, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageTariffBySurveyorRef returns every storage tariff matching the surveyor ref.
func (s *Store) FindStorageTariffBySurveyorRef(ctx context.Context, surveyorRef string) ([]StorageTariff, error) {
	const q = `SELECT tariff_no, storage_ref, voyage_ref, remarks, port_of_discharge, surveyor_ref
		FROM qnm.storage_tariff WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageTariffBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []StorageTariff
	for rows.Next() {
		var r StorageTariff
		if err := rows.Scan(&r.TariffNo, &r.StorageRef, &r.VoyageRef, &r.Remarks, &r.PortOfDischarge, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageTariffByVoyageRef returns every storage tariff matching the voyage ref.
func (s *Store) FindStorageTariffByVoyageRef(ctx context.Context, voyageRef string) ([]StorageTariff, error) {
	const q = `SELECT tariff_no, storage_ref, voyage_ref, remarks, port_of_discharge, surveyor_ref
		FROM qnm.storage_tariff WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageTariffByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageTariff
	for rows.Next() {
		var r StorageTariff
		if err := rows.Scan(&r.TariffNo, &r.StorageRef, &r.VoyageRef, &r.Remarks, &r.PortOfDischarge, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

