// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineAuditByAuditNo returns every marine audit matching the audit no.
func (s *Store) FindMarineAuditByAuditNo(ctx context.Context, auditNo string) ([]MarineAudit, error) {
	const q = `SELECT audit_no, marine_ref, vessel_name, port_of_loading, broker_ref, tax_amount
		FROM qnm.marine_audit WHERE audit_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []MarineAudit
	for rows.Next() {
		var r MarineAudit
		if err := rows.Scan(&r.AuditNo, &r.MarineRef, &r.VesselName, &r.PortOfLoading, &r.BrokerRef, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineAuditByPriority returns every marine audit matching the priority.
func (s *Store) FindMarineAuditByPriority(ctx context.Context, priority int) ([]MarineAudit, error) {
	const q = `SELECT audit_no, marine_ref, vessel_name, port_of_loading, broker_ref, tax_amount
		FROM qnm.marine_audit WHERE priority = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAuditByPriority: %w", err)
	}
	defer rows.Close()
	var out []MarineAudit
	for rows.Next() {
		var r MarineAudit
		if err := rows.Scan(&r.AuditNo, &r.MarineRef, &r.VesselName, &r.PortOfLoading, &r.BrokerRef, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineAuditWithinLimit recalculates marine audit so finance can reconcile.
func IsMarineAuditWithinLimit(amount float64, ceiling float64) bool {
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

// FindMarineAuditByPriority2 returns every marine audit matching the priority.
func (s *Store) FindMarineAuditByPriority2(ctx context.Context, priority int) ([]MarineAudit, error) {
	const q = `SELECT audit_no, marine_ref, vessel_name, port_of_loading, broker_ref, tax_amount
		FROM qnm.marine_audit WHERE priority = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAuditByPriority2: %w", err)
	}
	defer rows.Close()
	var out []MarineAudit
	for rows.Next() {
		var r MarineAudit
		if err := rows.Scan(&r.AuditNo, &r.MarineRef, &r.VesselName, &r.PortOfLoading, &r.BrokerRef, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

