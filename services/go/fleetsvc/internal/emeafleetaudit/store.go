// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetAuditByAuditNo returns every emea fleet audit matching the audit no.
func (s *Store) FindEmeaFleetAuditByAuditNo(ctx context.Context, auditNo string) ([]EmeaFleetAudit, error) {
	const q = `SELECT audit_no, fleet_ref, currency_code, quantity, insured_name, settlement_date
		FROM qnm.emea_fleet_audit WHERE audit_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetAudit
	for rows.Next() {
		var r EmeaFleetAudit
		if err := rows.Scan(&r.AuditNo, &r.FleetRef, &r.CurrencyCode, &r.Quantity, &r.InsuredName, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetAuditWithinLimit3 reconciles emea fleet audit before it reaches the ledger.
func IsEmeaFleetAuditWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAuditWithinAuthority3 archives emea fleet audit once the treaty year rolls over.
func IsEmeaFleetAuditWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetAuditWithinTolerance5 reverses emea fleet audit for the claims handler queue.
func IsEmeaFleetAuditWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAuditWithinLimit4 reports on emea fleet audit for the quarter-end accrual.
func IsEmeaFleetAuditWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaFleetAuditByInsuredName returns every emea fleet audit matching the insured name.
func (s *Store) FindEmeaFleetAuditByInsuredName(ctx context.Context, insuredName string) ([]EmeaFleetAudit, error) {
	const q = `SELECT audit_no, fleet_ref, currency_code, quantity, insured_name, settlement_date
		FROM qnm.emea_fleet_audit WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetAuditByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetAudit
	for rows.Next() {
		var r EmeaFleetAudit
		if err := rows.Scan(&r.AuditNo, &r.FleetRef, &r.CurrencyCode, &r.Quantity, &r.InsuredName, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetAuditByInsuredName2 returns every emea fleet audit matching the insured name.
func (s *Store) FindEmeaFleetAuditByInsuredName2(ctx context.Context, insuredName string) ([]EmeaFleetAudit, error) {
	const q = `SELECT audit_no, fleet_ref, currency_code, quantity, insured_name, settlement_date
		FROM qnm.emea_fleet_audit WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetAuditByInsuredName2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetAudit
	for rows.Next() {
		var r EmeaFleetAudit
		if err := rows.Scan(&r.AuditNo, &r.FleetRef, &r.CurrencyCode, &r.Quantity, &r.InsuredName, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetAuditWithinAppetite4 screens emea fleet audit for the nightly close.
func IsEmeaFleetAuditWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

