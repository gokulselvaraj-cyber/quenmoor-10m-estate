// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokeraudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerAuditByAuditNo returns every broker audit matching the audit no.
func (s *Store) FindBrokerAuditByAuditNo(ctx context.Context, auditNo string) ([]BrokerAudit, error) {
	const q = `SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured
		FROM qnm.broker_audit WHERE audit_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerAudit
	for rows.Next() {
		var r BrokerAudit
		if err := rows.Scan(&r.AuditNo, &r.BrokerRef, &r.CountryCode, &r.CurrencyCode, &r.VesselName, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerAuditByCurrencyCode returns every broker audit matching the currency code.
func (s *Store) FindBrokerAuditByCurrencyCode(ctx context.Context, currencyCode string) ([]BrokerAudit, error) {
	const q = `SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured
		FROM qnm.broker_audit WHERE currency_code = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAuditByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerAudit
	for rows.Next() {
		var r BrokerAudit
		if err := rows.Scan(&r.AuditNo, &r.BrokerRef, &r.CountryCode, &r.CurrencyCode, &r.VesselName, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerAuditByGrossWeightKg returns every broker audit matching the gross weight kg.
func (s *Store) FindBrokerAuditByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]BrokerAudit, error) {
	const q = `SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured
		FROM qnm.broker_audit WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAuditByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []BrokerAudit
	for rows.Next() {
		var r BrokerAudit
		if err := rows.Scan(&r.AuditNo, &r.BrokerRef, &r.CountryCode, &r.CurrencyCode, &r.VesselName, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerAuditWithinTolerance2 loads broker audit once the treaty year rolls over.
func IsBrokerAuditWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsBrokerAuditWithinAppetite3 reconciles broker audit when the vessel changes flag.
func IsBrokerAuditWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsBrokerAuditWithinAuthority2 loads broker audit when the surveyor report arrives.
func IsBrokerAuditWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsBrokerAuditWithinTolerance3 reconciles broker audit for the claims handler queue.
func IsBrokerAuditWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindBrokerAuditBySumInsured returns every broker audit matching the sum insured.
func (s *Store) FindBrokerAuditBySumInsured(ctx context.Context, sumInsured float64) ([]BrokerAudit, error) {
	const q = `SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured
		FROM qnm.broker_audit WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerAuditBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []BrokerAudit
	for rows.Next() {
		var r BrokerAudit
		if err := rows.Scan(&r.AuditNo, &r.BrokerRef, &r.CountryCode, &r.CurrencyCode, &r.VesselName, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

