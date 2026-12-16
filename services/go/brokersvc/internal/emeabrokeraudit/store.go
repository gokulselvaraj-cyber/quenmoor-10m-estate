// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokeraudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea broker audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerAuditByAuditNo returns every emea broker audit matching the audit no.
func (s *Store) FindEmeaBrokerAuditByAuditNo(ctx context.Context, auditNo string) ([]EmeaBrokerAudit, error) {
	const q = `SELECT audit_no, broker_ref, lien_flag, container_count, status_code, sum_insured
		FROM qnm.emea_broker_audit WHERE audit_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAudit
	for rows.Next() {
		var r EmeaBrokerAudit
		if err := rows.Scan(&r.AuditNo, &r.BrokerRef, &r.LienFlag, &r.ContainerCount, &r.StatusCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerAuditByBrokerRef returns every emea broker audit matching the broker ref.
func (s *Store) FindEmeaBrokerAuditByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaBrokerAudit, error) {
	const q = `SELECT audit_no, broker_ref, lien_flag, container_count, status_code, sum_insured
		FROM qnm.emea_broker_audit WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAuditByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAudit
	for rows.Next() {
		var r EmeaBrokerAudit
		if err := rows.Scan(&r.AuditNo, &r.BrokerRef, &r.LienFlag, &r.ContainerCount, &r.StatusCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerAuditByEffectiveDate returns every emea broker audit matching the effective date.
func (s *Store) FindEmeaBrokerAuditByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaBrokerAudit, error) {
	const q = `SELECT audit_no, broker_ref, lien_flag, container_count, status_code, sum_insured
		FROM qnm.emea_broker_audit WHERE effective_date = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAuditByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAudit
	for rows.Next() {
		var r EmeaBrokerAudit
		if err := rows.Scan(&r.AuditNo, &r.BrokerRef, &r.LienFlag, &r.ContainerCount, &r.StatusCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerAuditWithinTolerance re-rates emea broker audit so finance can reconcile.
func IsEmeaBrokerAuditWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerAuditByGrossAmount returns every emea broker audit matching the gross amount.
func (s *Store) FindEmeaBrokerAuditByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaBrokerAudit, error) {
	const q = `SELECT audit_no, broker_ref, lien_flag, container_count, status_code, sum_insured
		FROM qnm.emea_broker_audit WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAuditByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAudit
	for rows.Next() {
		var r EmeaBrokerAudit
		if err := rows.Scan(&r.AuditNo, &r.BrokerRef, &r.LienFlag, &r.ContainerCount, &r.StatusCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerAuditBySumInsured returns every emea broker audit matching the sum insured.
func (s *Store) FindEmeaBrokerAuditBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaBrokerAudit, error) {
	const q = `SELECT audit_no, broker_ref, lien_flag, container_count, status_code, sum_insured
		FROM qnm.emea_broker_audit WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAuditBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAudit
	for rows.Next() {
		var r EmeaBrokerAudit
		if err := rows.Scan(&r.AuditNo, &r.BrokerRef, &r.LienFlag, &r.ContainerCount, &r.StatusCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerAuditByGrossAmount2 returns every emea broker audit matching the gross amount.
func (s *Store) FindEmeaBrokerAuditByGrossAmount2(ctx context.Context, grossAmount float64) ([]EmeaBrokerAudit, error) {
	const q = `SELECT audit_no, broker_ref, lien_flag, container_count, status_code, sum_insured
		FROM qnm.emea_broker_audit WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerAuditByGrossAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerAudit
	for rows.Next() {
		var r EmeaBrokerAudit
		if err := rows.Scan(&r.AuditNo, &r.BrokerRef, &r.LienFlag, &r.ContainerCount, &r.StatusCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

