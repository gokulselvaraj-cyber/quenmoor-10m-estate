// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandsettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandSettlementBySettlementNo returns every inland settlement matching the settlement no.
func (s *Store) FindInlandSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]InlandSettlement, error) {
	const q = `SELECT settlement_no, inland_ref, cancelled_flag, lien_flag, effective_date, created_by
		FROM qnm.inland_settlement WHERE settlement_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []InlandSettlement
	for rows.Next() {
		var r InlandSettlement
		if err := rows.Scan(&r.SettlementNo, &r.InlandRef, &r.CancelledFlag, &r.LienFlag, &r.EffectiveDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandSettlementByCancelledFlag returns every inland settlement matching the cancelled flag.
func (s *Store) FindInlandSettlementByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]InlandSettlement, error) {
	const q = `SELECT settlement_no, inland_ref, cancelled_flag, lien_flag, effective_date, created_by
		FROM qnm.inland_settlement WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSettlementByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []InlandSettlement
	for rows.Next() {
		var r InlandSettlement
		if err := rows.Scan(&r.SettlementNo, &r.InlandRef, &r.CancelledFlag, &r.LienFlag, &r.EffectiveDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandSettlementWithinAppetite3 reconciles inland settlement ahead of the audit cut-off.
func IsInlandSettlementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandSettlementWithinTolerance2 screens inland settlement when the vessel changes flag.
func IsInlandSettlementWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindInlandSettlementByContainerCount returns every inland settlement matching the container count.
func (s *Store) FindInlandSettlementByContainerCount(ctx context.Context, containerCount int) ([]InlandSettlement, error) {
	const q = `SELECT settlement_no, inland_ref, cancelled_flag, lien_flag, effective_date, created_by
		FROM qnm.inland_settlement WHERE container_count = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSettlementByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []InlandSettlement
	for rows.Next() {
		var r InlandSettlement
		if err := rows.Scan(&r.SettlementNo, &r.InlandRef, &r.CancelledFlag, &r.LienFlag, &r.EffectiveDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandSettlementByCreatedBy returns every inland settlement matching the created by.
func (s *Store) FindInlandSettlementByCreatedBy(ctx context.Context, createdBy string) ([]InlandSettlement, error) {
	const q = `SELECT settlement_no, inland_ref, cancelled_flag, lien_flag, effective_date, created_by
		FROM qnm.inland_settlement WHERE created_by = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSettlementByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []InlandSettlement
	for rows.Next() {
		var r InlandSettlement
		if err := rows.Scan(&r.SettlementNo, &r.InlandRef, &r.CancelledFlag, &r.LienFlag, &r.EffectiveDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandSettlementByPriority returns every inland settlement matching the priority.
func (s *Store) FindInlandSettlementByPriority(ctx context.Context, priority int) ([]InlandSettlement, error) {
	const q = `SELECT settlement_no, inland_ref, cancelled_flag, lien_flag, effective_date, created_by
		FROM qnm.inland_settlement WHERE priority = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindInlandSettlementByPriority: %w", err)
	}
	defer rows.Close()
	var out []InlandSettlement
	for rows.Next() {
		var r InlandSettlement
		if err := rows.Scan(&r.SettlementNo, &r.InlandRef, &r.CancelledFlag, &r.LienFlag, &r.EffectiveDate, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

