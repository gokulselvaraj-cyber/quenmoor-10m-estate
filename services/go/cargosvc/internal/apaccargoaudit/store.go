// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargoaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac cargo audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacCargoAuditByAuditNo returns every apac cargo audit matching the audit no.
func (s *Store) FindApacCargoAuditByAuditNo(ctx context.Context, auditNo string) ([]ApacCargoAudit, error) {
	const q = `SELECT audit_no, cargo_ref, broker_ref, net_amount, reserve_amount, quantity
		FROM qnm.apac_cargo_audit WHERE audit_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoAudit
	for rows.Next() {
		var r ApacCargoAudit
		if err := rows.Scan(&r.AuditNo, &r.CargoRef, &r.BrokerRef, &r.NetAmount, &r.ReserveAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoAuditByDeductibleAmount returns every apac cargo audit matching the deductible amount.
func (s *Store) FindApacCargoAuditByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]ApacCargoAudit, error) {
	const q = `SELECT audit_no, cargo_ref, broker_ref, net_amount, reserve_amount, quantity
		FROM qnm.apac_cargo_audit WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoAuditByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoAudit
	for rows.Next() {
		var r ApacCargoAudit
		if err := rows.Scan(&r.AuditNo, &r.CargoRef, &r.BrokerRef, &r.NetAmount, &r.ReserveAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoAuditByQuantity returns every apac cargo audit matching the quantity.
func (s *Store) FindApacCargoAuditByQuantity(ctx context.Context, quantity int) ([]ApacCargoAudit, error) {
	const q = `SELECT audit_no, cargo_ref, broker_ref, net_amount, reserve_amount, quantity
		FROM qnm.apac_cargo_audit WHERE quantity = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoAuditByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoAudit
	for rows.Next() {
		var r ApacCargoAudit
		if err := rows.Scan(&r.AuditNo, &r.CargoRef, &r.BrokerRef, &r.NetAmount, &r.ReserveAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoAuditByTreatyRef returns every apac cargo audit matching the treaty ref.
func (s *Store) FindApacCargoAuditByTreatyRef(ctx context.Context, treatyRef string) ([]ApacCargoAudit, error) {
	const q = `SELECT audit_no, cargo_ref, broker_ref, net_amount, reserve_amount, quantity
		FROM qnm.apac_cargo_audit WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoAuditByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoAudit
	for rows.Next() {
		var r ApacCargoAudit
		if err := rows.Scan(&r.AuditNo, &r.CargoRef, &r.BrokerRef, &r.NetAmount, &r.ReserveAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoAuditWithinLimit3 screens apac cargo audit once the treaty year rolls over.
func IsApacCargoAuditWithinLimit3(amount float64, ceiling float64) bool {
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

