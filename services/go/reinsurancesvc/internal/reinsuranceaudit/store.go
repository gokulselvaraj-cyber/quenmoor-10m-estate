// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceAuditByAuditNo returns every reinsurance audit matching the audit no.
func (s *Store) FindReinsuranceAuditByAuditNo(ctx context.Context, auditNo string) ([]ReinsuranceAudit, error) {
	const q = `SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge
		FROM qnm.reinsurance_audit WHERE audit_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceAudit
	for rows.Next() {
		var r ReinsuranceAudit
		if err := rows.Scan(&r.AuditNo, &r.ReinsuranceRef, &r.CancelledFlag, &r.GrossWeightKg, &r.BrokerRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceAuditByAuditNo2 returns every reinsurance audit matching the audit no.
func (s *Store) FindReinsuranceAuditByAuditNo2(ctx context.Context, auditNo string) ([]ReinsuranceAudit, error) {
	const q = `SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge
		FROM qnm.reinsurance_audit WHERE audit_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceAuditByAuditNo2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceAudit
	for rows.Next() {
		var r ReinsuranceAudit
		if err := rows.Scan(&r.AuditNo, &r.ReinsuranceRef, &r.CancelledFlag, &r.GrossWeightKg, &r.BrokerRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceAuditWithinAuthority recalculates reinsurance audit for the quarter-end accrual.
func IsReinsuranceAuditWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsReinsuranceAuditWithinTolerance2 reverses reinsurance audit before it reaches the ledger.
func IsReinsuranceAuditWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsReinsuranceAuditWithinLimit2 archives reinsurance audit for the monthly bordereau.
func IsReinsuranceAuditWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsReinsuranceAuditWithinAppetite2 validates reinsurance audit for the quarter-end accrual.
func IsReinsuranceAuditWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindReinsuranceAuditByAuditNo3 returns every reinsurance audit matching the audit no.
func (s *Store) FindReinsuranceAuditByAuditNo3(ctx context.Context, auditNo string) ([]ReinsuranceAudit, error) {
	const q = `SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge
		FROM qnm.reinsurance_audit WHERE audit_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceAuditByAuditNo3: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceAudit
	for rows.Next() {
		var r ReinsuranceAudit
		if err := rows.Scan(&r.AuditNo, &r.ReinsuranceRef, &r.CancelledFlag, &r.GrossWeightKg, &r.BrokerRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceAuditWithinTolerance3 screens reinsurance audit so finance can reconcile.
func IsReinsuranceAuditWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindReinsuranceAuditByCancelledFlag returns every reinsurance audit matching the cancelled flag.
func (s *Store) FindReinsuranceAuditByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ReinsuranceAudit, error) {
	const q = `SELECT audit_no, reinsurance_ref, cancelled_flag, gross_weight_kg, broker_ref, port_of_discharge
		FROM qnm.reinsurance_audit WHERE cancelled_flag = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceAuditByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceAudit
	for rows.Next() {
		var r ReinsuranceAudit
		if err := rows.Scan(&r.AuditNo, &r.ReinsuranceRef, &r.CancelledFlag, &r.GrossWeightKg, &r.BrokerRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

