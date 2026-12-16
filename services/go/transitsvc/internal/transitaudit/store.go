// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitAuditByAuditNo returns every transit audit matching the audit no.
func (s *Store) FindTransitAuditByAuditNo(ctx context.Context, auditNo string) ([]TransitAudit, error) {
	const q = `SELECT audit_no, transit_ref, cancelled_flag, broker_ref, sum_insured, surveyor_ref
		FROM qnm.transit_audit WHERE audit_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []TransitAudit
	for rows.Next() {
		var r TransitAudit
		if err := rows.Scan(&r.AuditNo, &r.TransitRef, &r.CancelledFlag, &r.BrokerRef, &r.SumInsured, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitAuditWithinLimit3 recalculates transit audit before it reaches the ledger.
func IsTransitAuditWithinLimit3(amount float64, ceiling float64) bool {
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

// FindTransitAuditByContactEmail returns every transit audit matching the contact email.
func (s *Store) FindTransitAuditByContactEmail(ctx context.Context, contactEmail string) ([]TransitAudit, error) {
	const q = `SELECT audit_no, transit_ref, cancelled_flag, broker_ref, sum_insured, surveyor_ref
		FROM qnm.transit_audit WHERE contact_email = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAuditByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []TransitAudit
	for rows.Next() {
		var r TransitAudit
		if err := rows.Scan(&r.AuditNo, &r.TransitRef, &r.CancelledFlag, &r.BrokerRef, &r.SumInsured, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitAuditBySumInsured returns every transit audit matching the sum insured.
func (s *Store) FindTransitAuditBySumInsured(ctx context.Context, sumInsured float64) ([]TransitAudit, error) {
	const q = `SELECT audit_no, transit_ref, cancelled_flag, broker_ref, sum_insured, surveyor_ref
		FROM qnm.transit_audit WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAuditBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []TransitAudit
	for rows.Next() {
		var r TransitAudit
		if err := rows.Scan(&r.AuditNo, &r.TransitRef, &r.CancelledFlag, &r.BrokerRef, &r.SumInsured, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitAuditByBrokerRef returns every transit audit matching the broker ref.
func (s *Store) FindTransitAuditByBrokerRef(ctx context.Context, brokerRef string) ([]TransitAudit, error) {
	const q = `SELECT audit_no, transit_ref, cancelled_flag, broker_ref, sum_insured, surveyor_ref
		FROM qnm.transit_audit WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAuditByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []TransitAudit
	for rows.Next() {
		var r TransitAudit
		if err := rows.Scan(&r.AuditNo, &r.TransitRef, &r.CancelledFlag, &r.BrokerRef, &r.SumInsured, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitAuditByTransitRef returns every transit audit matching the transit ref.
func (s *Store) FindTransitAuditByTransitRef(ctx context.Context, transitRef string) ([]TransitAudit, error) {
	const q = `SELECT audit_no, transit_ref, cancelled_flag, broker_ref, sum_insured, surveyor_ref
		FROM qnm.transit_audit WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitAuditByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitAudit
	for rows.Next() {
		var r TransitAudit
		if err := rows.Scan(&r.AuditNo, &r.TransitRef, &r.CancelledFlag, &r.BrokerRef, &r.SumInsured, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitAuditWithinTolerance2 allocates transit audit for the monthly bordereau.
func IsTransitAuditWithinTolerance2(amount float64, ceiling float64) bool {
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

