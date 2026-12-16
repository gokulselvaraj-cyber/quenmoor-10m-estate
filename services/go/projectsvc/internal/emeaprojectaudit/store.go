// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectaudit

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea project audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectAuditByAuditNo returns every emea project audit matching the audit no.
func (s *Store) FindEmeaProjectAuditByAuditNo(ctx context.Context, auditNo string) ([]EmeaProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, net_amount, status_code, reserve_amount, deductible_amount
		FROM qnm.emea_project_audit WHERE audit_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectAudit
	for rows.Next() {
		var r EmeaProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.NetAmount, &r.StatusCode, &r.ReserveAmount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectAuditByExpiryDate returns every emea project audit matching the expiry date.
func (s *Store) FindEmeaProjectAuditByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, net_amount, status_code, reserve_amount, deductible_amount
		FROM qnm.emea_project_audit WHERE expiry_date = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectAuditByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectAudit
	for rows.Next() {
		var r EmeaProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.NetAmount, &r.StatusCode, &r.ReserveAmount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectAuditByQuantity returns every emea project audit matching the quantity.
func (s *Store) FindEmeaProjectAuditByQuantity(ctx context.Context, quantity int) ([]EmeaProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, net_amount, status_code, reserve_amount, deductible_amount
		FROM qnm.emea_project_audit WHERE quantity = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectAuditByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectAudit
	for rows.Next() {
		var r EmeaProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.NetAmount, &r.StatusCode, &r.ReserveAmount, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

