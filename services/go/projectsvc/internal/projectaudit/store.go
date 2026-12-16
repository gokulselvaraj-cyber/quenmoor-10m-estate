// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectAuditByAuditNo returns every project audit matching the audit no.
func (s *Store) FindProjectAuditByAuditNo(ctx context.Context, auditNo string) ([]ProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, updated_ts, gross_amount, expiry_date, created_ts
		FROM qnm.project_audit WHERE audit_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectAudit
	for rows.Next() {
		var r ProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.UpdatedTs, &r.GrossAmount, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectAuditByCreatedTs returns every project audit matching the created ts.
func (s *Store) FindProjectAuditByCreatedTs(ctx context.Context, createdTs time.Time) ([]ProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, updated_ts, gross_amount, expiry_date, created_ts
		FROM qnm.project_audit WHERE created_ts = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindProjectAuditByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ProjectAudit
	for rows.Next() {
		var r ProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.UpdatedTs, &r.GrossAmount, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectAuditWithinAuthority enriches project audit before it reaches the ledger.
func IsProjectAuditWithinAuthority(amount float64, ceiling float64) bool {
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

// FindProjectAuditByGrossAmount returns every project audit matching the gross amount.
func (s *Store) FindProjectAuditByGrossAmount(ctx context.Context, grossAmount float64) ([]ProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, updated_ts, gross_amount, expiry_date, created_ts
		FROM qnm.project_audit WHERE gross_amount = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectAuditByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ProjectAudit
	for rows.Next() {
		var r ProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.UpdatedTs, &r.GrossAmount, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectAuditBySettlementDate returns every project audit matching the settlement date.
func (s *Store) FindProjectAuditBySettlementDate(ctx context.Context, settlementDate time.Time) ([]ProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, updated_ts, gross_amount, expiry_date, created_ts
		FROM qnm.project_audit WHERE settlement_date = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindProjectAuditBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []ProjectAudit
	for rows.Next() {
		var r ProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.UpdatedTs, &r.GrossAmount, &r.ExpiryDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

