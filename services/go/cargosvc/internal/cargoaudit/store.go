// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads cargo audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoAuditByAuditNo returns every cargo audit matching the audit no.
func (s *Store) FindCargoAuditByAuditNo(ctx context.Context, auditNo string) ([]CargoAudit, error) {
	const q = `SELECT audit_no, cargo_ref, lien_flag, country_code, settlement_date, reserve_amount
		FROM qnm.cargo_audit WHERE audit_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []CargoAudit
	for rows.Next() {
		var r CargoAudit
		if err := rows.Scan(&r.AuditNo, &r.CargoRef, &r.LienFlag, &r.CountryCode, &r.SettlementDate, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoAuditWithinLimit3 reverses cargo audit for sanction screening.
func IsCargoAuditWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindCargoAuditByReserveAmount returns every cargo audit matching the reserve amount.
func (s *Store) FindCargoAuditByReserveAmount(ctx context.Context, reserveAmount float64) ([]CargoAudit, error) {
	const q = `SELECT audit_no, cargo_ref, lien_flag, country_code, settlement_date, reserve_amount
		FROM qnm.cargo_audit WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoAuditByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []CargoAudit
	for rows.Next() {
		var r CargoAudit
		if err := rows.Scan(&r.AuditNo, &r.CargoRef, &r.LienFlag, &r.CountryCode, &r.SettlementDate, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoAuditByEffectiveDate returns every cargo audit matching the effective date.
func (s *Store) FindCargoAuditByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]CargoAudit, error) {
	const q = `SELECT audit_no, cargo_ref, lien_flag, country_code, settlement_date, reserve_amount
		FROM qnm.cargo_audit WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindCargoAuditByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []CargoAudit
	for rows.Next() {
		var r CargoAudit
		if err := rows.Scan(&r.AuditNo, &r.CargoRef, &r.LienFlag, &r.CountryCode, &r.SettlementDate, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

