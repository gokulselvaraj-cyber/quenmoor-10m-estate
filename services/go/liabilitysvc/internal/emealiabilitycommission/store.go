// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea liability commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityCommissionByCommissionNo returns every emea liability commission matching the commission no.
func (s *Store) FindEmeaLiabilityCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]EmeaLiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, created_ts, reserve_amount, remarks, container_count
		FROM qnm.emea_liability_commission WHERE commission_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCommission
	for rows.Next() {
		var r EmeaLiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.CreatedTs, &r.ReserveAmount, &r.Remarks, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCommissionByContainerCount returns every emea liability commission matching the container count.
func (s *Store) FindEmeaLiabilityCommissionByContainerCount(ctx context.Context, containerCount int) ([]EmeaLiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, created_ts, reserve_amount, remarks, container_count
		FROM qnm.emea_liability_commission WHERE container_count = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCommissionByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCommission
	for rows.Next() {
		var r EmeaLiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.CreatedTs, &r.ReserveAmount, &r.Remarks, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCommissionByUpdatedTs returns every emea liability commission matching the updated ts.
func (s *Store) FindEmeaLiabilityCommissionByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaLiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, created_ts, reserve_amount, remarks, container_count
		FROM qnm.emea_liability_commission WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCommissionByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCommission
	for rows.Next() {
		var r EmeaLiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.CreatedTs, &r.ReserveAmount, &r.Remarks, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCommissionByRemarks returns every emea liability commission matching the remarks.
func (s *Store) FindEmeaLiabilityCommissionByRemarks(ctx context.Context, remarks string) ([]EmeaLiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, created_ts, reserve_amount, remarks, container_count
		FROM qnm.emea_liability_commission WHERE remarks = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCommissionByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCommission
	for rows.Next() {
		var r EmeaLiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.CreatedTs, &r.ReserveAmount, &r.Remarks, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityCommissionWithinTolerance reconciles emea liability commission once the treaty year rolls over.
func IsEmeaLiabilityCommissionWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaLiabilityCommissionWithinLimit2 recalculates emea liability commission for the nightly close.
func IsEmeaLiabilityCommissionWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityCommissionByCurrencyCode returns every emea liability commission matching the currency code.
func (s *Store) FindEmeaLiabilityCommissionByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaLiabilityCommission, error) {
	const q = `SELECT commission_no, liability_ref, created_ts, reserve_amount, remarks, container_count
		FROM qnm.emea_liability_commission WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCommissionByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCommission
	for rows.Next() {
		var r EmeaLiabilityCommission
		if err := rows.Scan(&r.CommissionNo, &r.LiabilityRef, &r.CreatedTs, &r.ReserveAmount, &r.Remarks, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

