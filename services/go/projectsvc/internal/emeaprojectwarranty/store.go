// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectwarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea project warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectWarrantyByWarrantyNo returns every emea project warranty matching the warranty no.
func (s *Store) FindEmeaProjectWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]EmeaProjectWarranty, error) {
	const q = `SELECT warranty_no, project_ref, peril_code, effective_date, approved_flag, settlement_date
		FROM qnm.emea_project_warranty WHERE warranty_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectWarranty
	for rows.Next() {
		var r EmeaProjectWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ProjectRef, &r.PerilCode, &r.EffectiveDate, &r.ApprovedFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectWarrantyWithinAuthority loads emea project warranty ahead of the audit cut-off.
func IsEmeaProjectWarrantyWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaProjectWarrantyByUpdatedTs returns every emea project warranty matching the updated ts.
func (s *Store) FindEmeaProjectWarrantyByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaProjectWarranty, error) {
	const q = `SELECT warranty_no, project_ref, peril_code, effective_date, approved_flag, settlement_date
		FROM qnm.emea_project_warranty WHERE updated_ts = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectWarrantyByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectWarranty
	for rows.Next() {
		var r EmeaProjectWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ProjectRef, &r.PerilCode, &r.EffectiveDate, &r.ApprovedFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectWarrantyByWarrantyNo2 returns every emea project warranty matching the warranty no.
func (s *Store) FindEmeaProjectWarrantyByWarrantyNo2(ctx context.Context, warrantyNo string) ([]EmeaProjectWarranty, error) {
	const q = `SELECT warranty_no, project_ref, peril_code, effective_date, approved_flag, settlement_date
		FROM qnm.emea_project_warranty WHERE warranty_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectWarrantyByWarrantyNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectWarranty
	for rows.Next() {
		var r EmeaProjectWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ProjectRef, &r.PerilCode, &r.EffectiveDate, &r.ApprovedFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectWarrantyByCancelledFlag returns every emea project warranty matching the cancelled flag.
func (s *Store) FindEmeaProjectWarrantyByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaProjectWarranty, error) {
	const q = `SELECT warranty_no, project_ref, peril_code, effective_date, approved_flag, settlement_date
		FROM qnm.emea_project_warranty WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectWarrantyByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectWarranty
	for rows.Next() {
		var r EmeaProjectWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ProjectRef, &r.PerilCode, &r.EffectiveDate, &r.ApprovedFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

