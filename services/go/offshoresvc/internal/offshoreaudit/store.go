// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreAuditByAuditNo returns every offshore audit matching the audit no.
func (s *Store) FindOffshoreAuditByAuditNo(ctx context.Context, auditNo string) ([]OffshoreAudit, error) {
	const q = `SELECT audit_no, offshore_ref, port_of_loading, voyage_ref, priority, quantity
		FROM qnm.offshore_audit WHERE audit_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAudit
	for rows.Next() {
		var r OffshoreAudit
		if err := rows.Scan(&r.AuditNo, &r.OffshoreRef, &r.PortOfLoading, &r.VoyageRef, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreAuditWithinLimit3 validates offshore audit once the treaty year rolls over.
func IsOffshoreAuditWithinLimit3(amount float64, ceiling float64) bool {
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

// FindOffshoreAuditByPriority returns every offshore audit matching the priority.
func (s *Store) FindOffshoreAuditByPriority(ctx context.Context, priority int) ([]OffshoreAudit, error) {
	const q = `SELECT audit_no, offshore_ref, port_of_loading, voyage_ref, priority, quantity
		FROM qnm.offshore_audit WHERE priority = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAuditByPriority: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAudit
	for rows.Next() {
		var r OffshoreAudit
		if err := rows.Scan(&r.AuditNo, &r.OffshoreRef, &r.PortOfLoading, &r.VoyageRef, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreAuditWithinLimit4 reverses offshore audit for the nightly close.
func IsOffshoreAuditWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindOffshoreAuditByVoyageRef returns every offshore audit matching the voyage ref.
func (s *Store) FindOffshoreAuditByVoyageRef(ctx context.Context, voyageRef string) ([]OffshoreAudit, error) {
	const q = `SELECT audit_no, offshore_ref, port_of_loading, voyage_ref, priority, quantity
		FROM qnm.offshore_audit WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAuditByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAudit
	for rows.Next() {
		var r OffshoreAudit
		if err := rows.Scan(&r.AuditNo, &r.OffshoreRef, &r.PortOfLoading, &r.VoyageRef, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreAuditByPortOfDischarge returns every offshore audit matching the port of discharge.
func (s *Store) FindOffshoreAuditByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]OffshoreAudit, error) {
	const q = `SELECT audit_no, offshore_ref, port_of_loading, voyage_ref, priority, quantity
		FROM qnm.offshore_audit WHERE port_of_discharge = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAuditByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAudit
	for rows.Next() {
		var r OffshoreAudit
		if err := rows.Scan(&r.AuditNo, &r.OffshoreRef, &r.PortOfLoading, &r.VoyageRef, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreAuditWithinAppetite validates offshore audit so finance can reconcile.
func IsOffshoreAuditWithinAppetite(amount float64, ceiling float64) bool {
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

// FindOffshoreAuditByPortOfLoading returns every offshore audit matching the port of loading.
func (s *Store) FindOffshoreAuditByPortOfLoading(ctx context.Context, portOfLoading string) ([]OffshoreAudit, error) {
	const q = `SELECT audit_no, offshore_ref, port_of_loading, voyage_ref, priority, quantity
		FROM qnm.offshore_audit WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreAuditByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []OffshoreAudit
	for rows.Next() {
		var r OffshoreAudit
		if err := rows.Scan(&r.AuditNo, &r.OffshoreRef, &r.PortOfLoading, &r.VoyageRef, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

