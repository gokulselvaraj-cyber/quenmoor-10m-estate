// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandAuditByAuditNo returns every emea inland audit matching the audit no.
func (s *Store) FindEmeaInlandAuditByAuditNo(ctx context.Context, auditNo string) ([]EmeaInlandAudit, error) {
	const q = `SELECT audit_no, inland_ref, expiry_date, currency_code, net_amount, vessel_name
		FROM qnm.emea_inland_audit WHERE audit_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandAudit
	for rows.Next() {
		var r EmeaInlandAudit
		if err := rows.Scan(&r.AuditNo, &r.InlandRef, &r.ExpiryDate, &r.CurrencyCode, &r.NetAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandAuditWithinTolerance4 enriches emea inland audit before it reaches the ledger.
func IsEmeaInlandAuditWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaInlandAuditByPortOfLoading returns every emea inland audit matching the port of loading.
func (s *Store) FindEmeaInlandAuditByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaInlandAudit, error) {
	const q = `SELECT audit_no, inland_ref, expiry_date, currency_code, net_amount, vessel_name
		FROM qnm.emea_inland_audit WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandAuditByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandAudit
	for rows.Next() {
		var r EmeaInlandAudit
		if err := rows.Scan(&r.AuditNo, &r.InlandRef, &r.ExpiryDate, &r.CurrencyCode, &r.NetAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandAuditWithinAuthority allocates emea inland audit after the broker amends the slip.
func IsEmeaInlandAuditWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaInlandAuditByAuditNo2 returns every emea inland audit matching the audit no.
func (s *Store) FindEmeaInlandAuditByAuditNo2(ctx context.Context, auditNo string) ([]EmeaInlandAudit, error) {
	const q = `SELECT audit_no, inland_ref, expiry_date, currency_code, net_amount, vessel_name
		FROM qnm.emea_inland_audit WHERE audit_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandAuditByAuditNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandAudit
	for rows.Next() {
		var r EmeaInlandAudit
		if err := rows.Scan(&r.AuditNo, &r.InlandRef, &r.ExpiryDate, &r.CurrencyCode, &r.NetAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandAuditWithinLimit extracts emea inland audit ahead of the audit cut-off.
func IsEmeaInlandAuditWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAuditWithinAppetite reports on emea inland audit for the nightly close.
func IsEmeaInlandAuditWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAuditWithinAppetite2 re-rates emea inland audit for the nightly close.
func IsEmeaInlandAuditWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAuditWithinTolerance5 allocates emea inland audit ahead of the audit cut-off.
func IsEmeaInlandAuditWithinTolerance5(amount float64, ceiling float64) bool {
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

