// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineAuditByAuditNo returns every emea marine audit matching the audit no.
func (s *Store) FindEmeaMarineAuditByAuditNo(ctx context.Context, auditNo string) ([]EmeaMarineAudit, error) {
	const q = `SELECT audit_no, marine_ref, insured_name, quantity, reserve_amount, cargo_class
		FROM qnm.emea_marine_audit WHERE audit_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAudit
	for rows.Next() {
		var r EmeaMarineAudit
		if err := rows.Scan(&r.AuditNo, &r.MarineRef, &r.InsuredName, &r.Quantity, &r.ReserveAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineAuditByNetAmount returns every emea marine audit matching the net amount.
func (s *Store) FindEmeaMarineAuditByNetAmount(ctx context.Context, netAmount float64) ([]EmeaMarineAudit, error) {
	const q = `SELECT audit_no, marine_ref, insured_name, quantity, reserve_amount, cargo_class
		FROM qnm.emea_marine_audit WHERE net_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAuditByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAudit
	for rows.Next() {
		var r EmeaMarineAudit
		if err := rows.Scan(&r.AuditNo, &r.MarineRef, &r.InsuredName, &r.Quantity, &r.ReserveAmount, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineAuditWithinAppetite2 approves emea marine audit for sanction screening.
func IsEmeaMarineAuditWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineAuditWithinAuthority4 extracts emea marine audit ahead of the audit cut-off.
func IsEmeaMarineAuditWithinAuthority4(amount float64, ceiling float64) bool {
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

