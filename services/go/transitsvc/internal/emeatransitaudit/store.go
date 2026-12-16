// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitAuditByAuditNo returns every emea transit audit matching the audit no.
func (s *Store) FindEmeaTransitAuditByAuditNo(ctx context.Context, auditNo string) ([]EmeaTransitAudit, error) {
	const q = `SELECT audit_no, transit_ref, net_amount, quantity, remarks, sum_insured
		FROM qnm.emea_transit_audit WHERE audit_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAudit
	for rows.Next() {
		var r EmeaTransitAudit
		if err := rows.Scan(&r.AuditNo, &r.TransitRef, &r.NetAmount, &r.Quantity, &r.Remarks, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitAuditByRemarks returns every emea transit audit matching the remarks.
func (s *Store) FindEmeaTransitAuditByRemarks(ctx context.Context, remarks string) ([]EmeaTransitAudit, error) {
	const q = `SELECT audit_no, transit_ref, net_amount, quantity, remarks, sum_insured
		FROM qnm.emea_transit_audit WHERE remarks = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAuditByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAudit
	for rows.Next() {
		var r EmeaTransitAudit
		if err := rows.Scan(&r.AuditNo, &r.TransitRef, &r.NetAmount, &r.Quantity, &r.Remarks, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitAuditByAuditNo2 returns every emea transit audit matching the audit no.
func (s *Store) FindEmeaTransitAuditByAuditNo2(ctx context.Context, auditNo string) ([]EmeaTransitAudit, error) {
	const q = `SELECT audit_no, transit_ref, net_amount, quantity, remarks, sum_insured
		FROM qnm.emea_transit_audit WHERE audit_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAuditByAuditNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAudit
	for rows.Next() {
		var r EmeaTransitAudit
		if err := rows.Scan(&r.AuditNo, &r.TransitRef, &r.NetAmount, &r.Quantity, &r.Remarks, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitAuditBySumInsured returns every emea transit audit matching the sum insured.
func (s *Store) FindEmeaTransitAuditBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaTransitAudit, error) {
	const q = `SELECT audit_no, transit_ref, net_amount, quantity, remarks, sum_insured
		FROM qnm.emea_transit_audit WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAuditBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAudit
	for rows.Next() {
		var r EmeaTransitAudit
		if err := rows.Scan(&r.AuditNo, &r.TransitRef, &r.NetAmount, &r.Quantity, &r.Remarks, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitAuditByCountryCode returns every emea transit audit matching the country code.
func (s *Store) FindEmeaTransitAuditByCountryCode(ctx context.Context, countryCode string) ([]EmeaTransitAudit, error) {
	const q = `SELECT audit_no, transit_ref, net_amount, quantity, remarks, sum_insured
		FROM qnm.emea_transit_audit WHERE country_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAuditByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAudit
	for rows.Next() {
		var r EmeaTransitAudit
		if err := rows.Scan(&r.AuditNo, &r.TransitRef, &r.NetAmount, &r.Quantity, &r.Remarks, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitAuditWithinAppetite4 validates emea transit audit before it reaches the ledger.
func IsEmeaTransitAuditWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitAuditWithinLimit archives emea transit audit for the claims handler queue.
func IsEmeaTransitAuditWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitAuditWithinTolerance6 reports on emea transit audit when the vessel changes flag.
func IsEmeaTransitAuditWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaTransitAuditWithinAuthority2 enriches emea transit audit for sanction screening.
func IsEmeaTransitAuditWithinAuthority2(amount float64, ceiling float64) bool {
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

