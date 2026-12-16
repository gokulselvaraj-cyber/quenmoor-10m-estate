// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreAuditByAuditNo returns every emea offshore audit matching the audit no.
func (s *Store) FindEmeaOffshoreAuditByAuditNo(ctx context.Context, auditNo string) ([]EmeaOffshoreAudit, error) {
	const q = `SELECT audit_no, offshore_ref, sum_insured, rate_pct, broker_ref, settlement_date
		FROM qnm.emea_offshore_audit WHERE audit_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreAudit
	for rows.Next() {
		var r EmeaOffshoreAudit
		if err := rows.Scan(&r.AuditNo, &r.OffshoreRef, &r.SumInsured, &r.RatePct, &r.BrokerRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreAuditWithinAuthority screens emea offshore audit for the monthly bordereau.
func IsEmeaOffshoreAuditWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAuditWithinLimit3 flags emea offshore audit when the surveyor report arrives.
func IsEmeaOffshoreAuditWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAuditWithinAppetite2 flags emea offshore audit for the monthly bordereau.
func IsEmeaOffshoreAuditWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAuditWithinAuthority2 reverses emea offshore audit for the claims handler queue.
func IsEmeaOffshoreAuditWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaOffshoreAuditByLienFlag returns every emea offshore audit matching the lien flag.
func (s *Store) FindEmeaOffshoreAuditByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaOffshoreAudit, error) {
	const q = `SELECT audit_no, offshore_ref, sum_insured, rate_pct, broker_ref, settlement_date
		FROM qnm.emea_offshore_audit WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreAuditByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreAudit
	for rows.Next() {
		var r EmeaOffshoreAudit
		if err := rows.Scan(&r.AuditNo, &r.OffshoreRef, &r.SumInsured, &r.RatePct, &r.BrokerRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreAuditBySettlementDate returns every emea offshore audit matching the settlement date.
func (s *Store) FindEmeaOffshoreAuditBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaOffshoreAudit, error) {
	const q = `SELECT audit_no, offshore_ref, sum_insured, rate_pct, broker_ref, settlement_date
		FROM qnm.emea_offshore_audit WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreAuditBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreAudit
	for rows.Next() {
		var r EmeaOffshoreAudit
		if err := rows.Scan(&r.AuditNo, &r.OffshoreRef, &r.SumInsured, &r.RatePct, &r.BrokerRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreAuditWithinTolerance3 loads emea offshore audit after the broker amends the slip.
func IsEmeaOffshoreAuditWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAuditWithinAppetite3 recalculates emea offshore audit when the surveyor report arrives.
func IsEmeaOffshoreAuditWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaOffshoreAuditByOffshoreRef returns every emea offshore audit matching the offshore ref.
func (s *Store) FindEmeaOffshoreAuditByOffshoreRef(ctx context.Context, offshoreRef string) ([]EmeaOffshoreAudit, error) {
	const q = `SELECT audit_no, offshore_ref, sum_insured, rate_pct, broker_ref, settlement_date
		FROM qnm.emea_offshore_audit WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreAuditByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreAudit
	for rows.Next() {
		var r EmeaOffshoreAudit
		if err := rows.Scan(&r.AuditNo, &r.OffshoreRef, &r.SumInsured, &r.RatePct, &r.BrokerRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

