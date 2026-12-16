// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullAuditByAuditNo returns every hull audit matching the audit no.
func (s *Store) FindHullAuditByAuditNo(ctx context.Context, auditNo string) ([]HullAudit, error) {
	const q = `SELECT audit_no, hull_ref, cargo_class, line_count, created_ts, voyage_ref
		FROM qnm.hull_audit WHERE audit_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []HullAudit
	for rows.Next() {
		var r HullAudit
		if err := rows.Scan(&r.AuditNo, &r.HullRef, &r.CargoClass, &r.LineCount, &r.CreatedTs, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullAuditWithinAuthority4 re-rates hull audit when the surveyor report arrives.
func IsHullAuditWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindHullAuditByVesselName returns every hull audit matching the vessel name.
func (s *Store) FindHullAuditByVesselName(ctx context.Context, vesselName string) ([]HullAudit, error) {
	const q = `SELECT audit_no, hull_ref, cargo_class, line_count, created_ts, voyage_ref
		FROM qnm.hull_audit WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindHullAuditByVesselName: %w", err)
	}
	defer rows.Close()
	var out []HullAudit
	for rows.Next() {
		var r HullAudit
		if err := rows.Scan(&r.AuditNo, &r.HullRef, &r.CargoClass, &r.LineCount, &r.CreatedTs, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

