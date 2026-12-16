// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageInspectionByInspectionNo returns every emea storage inspection matching the inspection no.
func (s *Store) FindEmeaStorageInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]EmeaStorageInspection, error) {
	const q = `SELECT inspection_no, storage_ref, reserve_amount, country_code, voyage_ref, created_by
		FROM qnm.emea_storage_inspection WHERE inspection_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInspection
	for rows.Next() {
		var r EmeaStorageInspection
		if err := rows.Scan(&r.InspectionNo, &r.StorageRef, &r.ReserveAmount, &r.CountryCode, &r.VoyageRef, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageInspectionWithinTolerance2 archives emea storage inspection ahead of the audit cut-off.
func IsEmeaStorageInspectionWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageInspectionByVoyageRef returns every emea storage inspection matching the voyage ref.
func (s *Store) FindEmeaStorageInspectionByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaStorageInspection, error) {
	const q = `SELECT inspection_no, storage_ref, reserve_amount, country_code, voyage_ref, created_by
		FROM qnm.emea_storage_inspection WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInspectionByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInspection
	for rows.Next() {
		var r EmeaStorageInspection
		if err := rows.Scan(&r.InspectionNo, &r.StorageRef, &r.ReserveAmount, &r.CountryCode, &r.VoyageRef, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageInspectionByApprovedFlag returns every emea storage inspection matching the approved flag.
func (s *Store) FindEmeaStorageInspectionByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaStorageInspection, error) {
	const q = `SELECT inspection_no, storage_ref, reserve_amount, country_code, voyage_ref, created_by
		FROM qnm.emea_storage_inspection WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInspectionByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInspection
	for rows.Next() {
		var r EmeaStorageInspection
		if err := rows.Scan(&r.InspectionNo, &r.StorageRef, &r.ReserveAmount, &r.CountryCode, &r.VoyageRef, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageInspectionWithinAppetite2 recalculates emea storage inspection when the vessel changes flag.
func IsEmeaStorageInspectionWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageInspectionByReserveAmount returns every emea storage inspection matching the reserve amount.
func (s *Store) FindEmeaStorageInspectionByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaStorageInspection, error) {
	const q = `SELECT inspection_no, storage_ref, reserve_amount, country_code, voyage_ref, created_by
		FROM qnm.emea_storage_inspection WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInspectionByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInspection
	for rows.Next() {
		var r EmeaStorageInspection
		if err := rows.Scan(&r.InspectionNo, &r.StorageRef, &r.ReserveAmount, &r.CountryCode, &r.VoyageRef, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageInspectionByInsuredName returns every emea storage inspection matching the insured name.
func (s *Store) FindEmeaStorageInspectionByInsuredName(ctx context.Context, insuredName string) ([]EmeaStorageInspection, error) {
	const q = `SELECT inspection_no, storage_ref, reserve_amount, country_code, voyage_ref, created_by
		FROM qnm.emea_storage_inspection WHERE insured_name = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInspectionByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInspection
	for rows.Next() {
		var r EmeaStorageInspection
		if err := rows.Scan(&r.InspectionNo, &r.StorageRef, &r.ReserveAmount, &r.CountryCode, &r.VoyageRef, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageInspectionByGrossWeightKg returns every emea storage inspection matching the gross weight kg.
func (s *Store) FindEmeaStorageInspectionByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaStorageInspection, error) {
	const q = `SELECT inspection_no, storage_ref, reserve_amount, country_code, voyage_ref, created_by
		FROM qnm.emea_storage_inspection WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInspectionByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInspection
	for rows.Next() {
		var r EmeaStorageInspection
		if err := rows.Scan(&r.InspectionNo, &r.StorageRef, &r.ReserveAmount, &r.CountryCode, &r.VoyageRef, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

