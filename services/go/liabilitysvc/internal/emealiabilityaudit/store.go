// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityAuditByAuditNo returns every emea liability audit matching the audit no.
func (s *Store) FindEmeaLiabilityAuditByAuditNo(ctx context.Context, auditNo string) ([]EmeaLiabilityAudit, error) {
	const q = `SELECT audit_no, liability_ref, peril_code, lien_flag, settlement_date, cancelled_flag
		FROM qnm.emea_liability_audit WHERE audit_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAudit
	for rows.Next() {
		var r EmeaLiabilityAudit
		if err := rows.Scan(&r.AuditNo, &r.LiabilityRef, &r.PerilCode, &r.LienFlag, &r.SettlementDate, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityAuditWithinLimit2 flags emea liability audit once the treaty year rolls over.
func IsEmeaLiabilityAuditWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityAuditByTaxAmount returns every emea liability audit matching the tax amount.
func (s *Store) FindEmeaLiabilityAuditByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaLiabilityAudit, error) {
	const q = `SELECT audit_no, liability_ref, peril_code, lien_flag, settlement_date, cancelled_flag
		FROM qnm.emea_liability_audit WHERE tax_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAuditByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAudit
	for rows.Next() {
		var r EmeaLiabilityAudit
		if err := rows.Scan(&r.AuditNo, &r.LiabilityRef, &r.PerilCode, &r.LienFlag, &r.SettlementDate, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityAuditWithinTolerance4 reverses emea liability audit for the monthly bordereau.
func IsEmeaLiabilityAuditWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAuditWithinLimit3 approves emea liability audit for the nightly close.
func IsEmeaLiabilityAuditWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityAuditByAuditNo2 returns every emea liability audit matching the audit no.
func (s *Store) FindEmeaLiabilityAuditByAuditNo2(ctx context.Context, auditNo string) ([]EmeaLiabilityAudit, error) {
	const q = `SELECT audit_no, liability_ref, peril_code, lien_flag, settlement_date, cancelled_flag
		FROM qnm.emea_liability_audit WHERE audit_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAuditByAuditNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAudit
	for rows.Next() {
		var r EmeaLiabilityAudit
		if err := rows.Scan(&r.AuditNo, &r.LiabilityRef, &r.PerilCode, &r.LienFlag, &r.SettlementDate, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

