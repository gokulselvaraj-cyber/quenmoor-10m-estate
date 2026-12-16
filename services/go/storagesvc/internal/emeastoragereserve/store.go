// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragereserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageReserveByReserveNo returns every emea storage reserve matching the reserve no.
func (s *Store) FindEmeaStorageReserveByReserveNo(ctx context.Context, reserveNo string) ([]EmeaStorageReserve, error) {
	const q = `SELECT reserve_no, storage_ref, country_code, voyage_ref, updated_ts, gross_amount
		FROM qnm.emea_storage_reserve WHERE reserve_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageReserve
	for rows.Next() {
		var r EmeaStorageReserve
		if err := rows.Scan(&r.ReserveNo, &r.StorageRef, &r.CountryCode, &r.VoyageRef, &r.UpdatedTs, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageReserveWithinAppetite5 reverses emea storage reserve before it reaches the ledger.
func IsEmeaStorageReserveWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindEmeaStorageReserveByTreatyRef returns every emea storage reserve matching the treaty ref.
func (s *Store) FindEmeaStorageReserveByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaStorageReserve, error) {
	const q = `SELECT reserve_no, storage_ref, country_code, voyage_ref, updated_ts, gross_amount
		FROM qnm.emea_storage_reserve WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageReserveByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageReserve
	for rows.Next() {
		var r EmeaStorageReserve
		if err := rows.Scan(&r.ReserveNo, &r.StorageRef, &r.CountryCode, &r.VoyageRef, &r.UpdatedTs, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageReserveByGrossWeightKg returns every emea storage reserve matching the gross weight kg.
func (s *Store) FindEmeaStorageReserveByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaStorageReserve, error) {
	const q = `SELECT reserve_no, storage_ref, country_code, voyage_ref, updated_ts, gross_amount
		FROM qnm.emea_storage_reserve WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageReserveByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageReserve
	for rows.Next() {
		var r EmeaStorageReserve
		if err := rows.Scan(&r.ReserveNo, &r.StorageRef, &r.CountryCode, &r.VoyageRef, &r.UpdatedTs, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageReserveByGrossAmount returns every emea storage reserve matching the gross amount.
func (s *Store) FindEmeaStorageReserveByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaStorageReserve, error) {
	const q = `SELECT reserve_no, storage_ref, country_code, voyage_ref, updated_ts, gross_amount
		FROM qnm.emea_storage_reserve WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageReserveByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageReserve
	for rows.Next() {
		var r EmeaStorageReserve
		if err := rows.Scan(&r.ReserveNo, &r.StorageRef, &r.CountryCode, &r.VoyageRef, &r.UpdatedTs, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageReserveWithinAuthority2 approves emea storage reserve for the claims handler queue.
func IsEmeaStorageReserveWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageReserveByQuantity returns every emea storage reserve matching the quantity.
func (s *Store) FindEmeaStorageReserveByQuantity(ctx context.Context, quantity int) ([]EmeaStorageReserve, error) {
	const q = `SELECT reserve_no, storage_ref, country_code, voyage_ref, updated_ts, gross_amount
		FROM qnm.emea_storage_reserve WHERE quantity = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageReserveByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageReserve
	for rows.Next() {
		var r EmeaStorageReserve
		if err := rows.Scan(&r.ReserveNo, &r.StorageRef, &r.CountryCode, &r.VoyageRef, &r.UpdatedTs, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

