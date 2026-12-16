// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageCommissionByCommissionNo returns every emea storage commission matching the commission no.
func (s *Store) FindEmeaStorageCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]EmeaStorageCommission, error) {
	const q = `SELECT commission_no, storage_ref, updated_ts, quantity, line_count, remarks
		FROM qnm.emea_storage_commission WHERE commission_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCommission
	for rows.Next() {
		var r EmeaStorageCommission
		if err := rows.Scan(&r.CommissionNo, &r.StorageRef, &r.UpdatedTs, &r.Quantity, &r.LineCount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCommissionByCreatedBy returns every emea storage commission matching the created by.
func (s *Store) FindEmeaStorageCommissionByCreatedBy(ctx context.Context, createdBy string) ([]EmeaStorageCommission, error) {
	const q = `SELECT commission_no, storage_ref, updated_ts, quantity, line_count, remarks
		FROM qnm.emea_storage_commission WHERE created_by = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCommissionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCommission
	for rows.Next() {
		var r EmeaStorageCommission
		if err := rows.Scan(&r.CommissionNo, &r.StorageRef, &r.UpdatedTs, &r.Quantity, &r.LineCount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageCommissionWithinTolerance2 extracts emea storage commission for sanction screening.
func IsEmeaStorageCommissionWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageCommissionByGrossWeightKg returns every emea storage commission matching the gross weight kg.
func (s *Store) FindEmeaStorageCommissionByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaStorageCommission, error) {
	const q = `SELECT commission_no, storage_ref, updated_ts, quantity, line_count, remarks
		FROM qnm.emea_storage_commission WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCommissionByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCommission
	for rows.Next() {
		var r EmeaStorageCommission
		if err := rows.Scan(&r.CommissionNo, &r.StorageRef, &r.UpdatedTs, &r.Quantity, &r.LineCount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageCommissionByRatePct returns every emea storage commission matching the rate pct.
func (s *Store) FindEmeaStorageCommissionByRatePct(ctx context.Context, ratePct float64) ([]EmeaStorageCommission, error) {
	const q = `SELECT commission_no, storage_ref, updated_ts, quantity, line_count, remarks
		FROM qnm.emea_storage_commission WHERE rate_pct = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCommissionByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCommission
	for rows.Next() {
		var r EmeaStorageCommission
		if err := rows.Scan(&r.CommissionNo, &r.StorageRef, &r.UpdatedTs, &r.Quantity, &r.LineCount, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageCommissionWithinAuthority2 re-rates emea storage commission for sanction screening.
func IsEmeaStorageCommissionWithinAuthority2(amount float64, ceiling float64) bool {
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

