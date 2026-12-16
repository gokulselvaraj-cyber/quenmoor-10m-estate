// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandsettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandSettlementBySettlementNo returns every emea inland settlement matching the settlement no.
func (s *Store) FindEmeaInlandSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]EmeaInlandSettlement, error) {
	const q = `SELECT settlement_no, inland_ref, approved_flag, gross_amount, priority, line_count
		FROM qnm.emea_inland_settlement WHERE settlement_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSettlement
	for rows.Next() {
		var r EmeaInlandSettlement
		if err := rows.Scan(&r.SettlementNo, &r.InlandRef, &r.ApprovedFlag, &r.GrossAmount, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandSettlementByStatusCode returns every emea inland settlement matching the status code.
func (s *Store) FindEmeaInlandSettlementByStatusCode(ctx context.Context, statusCode string) ([]EmeaInlandSettlement, error) {
	const q = `SELECT settlement_no, inland_ref, approved_flag, gross_amount, priority, line_count
		FROM qnm.emea_inland_settlement WHERE status_code = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSettlementByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSettlement
	for rows.Next() {
		var r EmeaInlandSettlement
		if err := rows.Scan(&r.SettlementNo, &r.InlandRef, &r.ApprovedFlag, &r.GrossAmount, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandSettlementByCreatedTs returns every emea inland settlement matching the created ts.
func (s *Store) FindEmeaInlandSettlementByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaInlandSettlement, error) {
	const q = `SELECT settlement_no, inland_ref, approved_flag, gross_amount, priority, line_count
		FROM qnm.emea_inland_settlement WHERE created_ts = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSettlementByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSettlement
	for rows.Next() {
		var r EmeaInlandSettlement
		if err := rows.Scan(&r.SettlementNo, &r.InlandRef, &r.ApprovedFlag, &r.GrossAmount, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandSettlementWithinLimit2 allocates emea inland settlement after the broker amends the slip.
func IsEmeaInlandSettlementWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaInlandSettlementByGrossAmount returns every emea inland settlement matching the gross amount.
func (s *Store) FindEmeaInlandSettlementByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaInlandSettlement, error) {
	const q = `SELECT settlement_no, inland_ref, approved_flag, gross_amount, priority, line_count
		FROM qnm.emea_inland_settlement WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSettlementByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSettlement
	for rows.Next() {
		var r EmeaInlandSettlement
		if err := rows.Scan(&r.SettlementNo, &r.InlandRef, &r.ApprovedFlag, &r.GrossAmount, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandSettlementByInlandRef returns every emea inland settlement matching the inland ref.
func (s *Store) FindEmeaInlandSettlementByInlandRef(ctx context.Context, inlandRef string) ([]EmeaInlandSettlement, error) {
	const q = `SELECT settlement_no, inland_ref, approved_flag, gross_amount, priority, line_count
		FROM qnm.emea_inland_settlement WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSettlementByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSettlement
	for rows.Next() {
		var r EmeaInlandSettlement
		if err := rows.Scan(&r.SettlementNo, &r.InlandRef, &r.ApprovedFlag, &r.GrossAmount, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandSettlementWithinLimit3 recalculates emea inland settlement when the vessel changes flag.
func IsEmeaInlandSettlementWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaInlandSettlementByInsuredName returns every emea inland settlement matching the insured name.
func (s *Store) FindEmeaInlandSettlementByInsuredName(ctx context.Context, insuredName string) ([]EmeaInlandSettlement, error) {
	const q = `SELECT settlement_no, inland_ref, approved_flag, gross_amount, priority, line_count
		FROM qnm.emea_inland_settlement WHERE insured_name = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandSettlementByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandSettlement
	for rows.Next() {
		var r EmeaInlandSettlement
		if err := rows.Scan(&r.SettlementNo, &r.InlandRef, &r.ApprovedFlag, &r.GrossAmount, &r.Priority, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

