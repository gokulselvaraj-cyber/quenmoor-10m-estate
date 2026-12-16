// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea reinsurance audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceAuditByAuditNo returns every emea reinsurance audit matching the audit no.
func (s *Store) FindEmeaReinsuranceAuditByAuditNo(ctx context.Context, auditNo string) ([]EmeaReinsuranceAudit, error) {
	const q = `SELECT audit_no, reinsurance_ref, rate_pct, gross_amount, sum_insured, deductible_amount
		FROM qnm.emea_reinsurance_audit WHERE audit_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAudit
	for rows.Next() {
		var r EmeaReinsuranceAudit
		if err := rows.Scan(&r.AuditNo, &r.ReinsuranceRef, &r.RatePct, &r.GrossAmount, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceAuditWithinTolerance2 extracts emea reinsurance audit for sanction screening.
func IsEmeaReinsuranceAuditWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceAuditByBrokerRef returns every emea reinsurance audit matching the broker ref.
func (s *Store) FindEmeaReinsuranceAuditByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaReinsuranceAudit, error) {
	const q = `SELECT audit_no, reinsurance_ref, rate_pct, gross_amount, sum_insured, deductible_amount
		FROM qnm.emea_reinsurance_audit WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAuditByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAudit
	for rows.Next() {
		var r EmeaReinsuranceAudit
		if err := rows.Scan(&r.AuditNo, &r.ReinsuranceRef, &r.RatePct, &r.GrossAmount, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceAuditByNetAmount returns every emea reinsurance audit matching the net amount.
func (s *Store) FindEmeaReinsuranceAuditByNetAmount(ctx context.Context, netAmount float64) ([]EmeaReinsuranceAudit, error) {
	const q = `SELECT audit_no, reinsurance_ref, rate_pct, gross_amount, sum_insured, deductible_amount
		FROM qnm.emea_reinsurance_audit WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAuditByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAudit
	for rows.Next() {
		var r EmeaReinsuranceAudit
		if err := rows.Scan(&r.AuditNo, &r.ReinsuranceRef, &r.RatePct, &r.GrossAmount, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceAuditByBrokerRef2 returns every emea reinsurance audit matching the broker ref.
func (s *Store) FindEmeaReinsuranceAuditByBrokerRef2(ctx context.Context, brokerRef string) ([]EmeaReinsuranceAudit, error) {
	const q = `SELECT audit_no, reinsurance_ref, rate_pct, gross_amount, sum_insured, deductible_amount
		FROM qnm.emea_reinsurance_audit WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAuditByBrokerRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAudit
	for rows.Next() {
		var r EmeaReinsuranceAudit
		if err := rows.Scan(&r.AuditNo, &r.ReinsuranceRef, &r.RatePct, &r.GrossAmount, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceAuditBySettlementDate returns every emea reinsurance audit matching the settlement date.
func (s *Store) FindEmeaReinsuranceAuditBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaReinsuranceAudit, error) {
	const q = `SELECT audit_no, reinsurance_ref, rate_pct, gross_amount, sum_insured, deductible_amount
		FROM qnm.emea_reinsurance_audit WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAuditBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAudit
	for rows.Next() {
		var r EmeaReinsuranceAudit
		if err := rows.Scan(&r.AuditNo, &r.ReinsuranceRef, &r.RatePct, &r.GrossAmount, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceAuditByContainerCount returns every emea reinsurance audit matching the container count.
func (s *Store) FindEmeaReinsuranceAuditByContainerCount(ctx context.Context, containerCount int) ([]EmeaReinsuranceAudit, error) {
	const q = `SELECT audit_no, reinsurance_ref, rate_pct, gross_amount, sum_insured, deductible_amount
		FROM qnm.emea_reinsurance_audit WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAuditByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAudit
	for rows.Next() {
		var r EmeaReinsuranceAudit
		if err := rows.Scan(&r.AuditNo, &r.ReinsuranceRef, &r.RatePct, &r.GrossAmount, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceAuditWithinAppetite3 reverses emea reinsurance audit once the treaty year rolls over.
func IsEmeaReinsuranceAuditWithinAppetite3(amount float64, ceiling float64) bool {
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

