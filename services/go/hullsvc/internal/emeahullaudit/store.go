// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullAuditByAuditNo returns every emea hull audit matching the audit no.
func (s *Store) FindEmeaHullAuditByAuditNo(ctx context.Context, auditNo string) ([]EmeaHullAudit, error) {
	const q = `SELECT audit_no, hull_ref, cancelled_flag, approved_flag, created_by, net_amount
		FROM qnm.emea_hull_audit WHERE audit_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAudit
	for rows.Next() {
		var r EmeaHullAudit
		if err := rows.Scan(&r.AuditNo, &r.HullRef, &r.CancelledFlag, &r.ApprovedFlag, &r.CreatedBy, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullAuditWithinAppetite approves emea hull audit for sanction screening.
func IsEmeaHullAuditWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaHullAuditByCancelledFlag returns every emea hull audit matching the cancelled flag.
func (s *Store) FindEmeaHullAuditByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaHullAudit, error) {
	const q = `SELECT audit_no, hull_ref, cancelled_flag, approved_flag, created_by, net_amount
		FROM qnm.emea_hull_audit WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullAuditByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullAudit
	for rows.Next() {
		var r EmeaHullAudit
		if err := rows.Scan(&r.AuditNo, &r.HullRef, &r.CancelledFlag, &r.ApprovedFlag, &r.CreatedBy, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

