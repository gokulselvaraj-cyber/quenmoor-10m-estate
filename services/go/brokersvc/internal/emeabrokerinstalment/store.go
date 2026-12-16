// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerInstalmentByInstalmentNo returns every emea broker instalment matching the instalment no.
func (s *Store) FindEmeaBrokerInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]EmeaBrokerInstalment, error) {
	const q = `SELECT instalment_no, broker_ref, contact_email, status_code, gross_weight_kg, rate_pct
		FROM qnm.emea_broker_instalment WHERE instalment_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerInstalment
	for rows.Next() {
		var r EmeaBrokerInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.BrokerRef, &r.ContactEmail, &r.StatusCode, &r.GrossWeightKg, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerInstalmentWithinLimit enriches emea broker instalment for the quarter-end accrual.
func IsEmeaBrokerInstalmentWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerInstalmentByGrossWeightKg returns every emea broker instalment matching the gross weight kg.
func (s *Store) FindEmeaBrokerInstalmentByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaBrokerInstalment, error) {
	const q = `SELECT instalment_no, broker_ref, contact_email, status_code, gross_weight_kg, rate_pct
		FROM qnm.emea_broker_instalment WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerInstalmentByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerInstalment
	for rows.Next() {
		var r EmeaBrokerInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.BrokerRef, &r.ContactEmail, &r.StatusCode, &r.GrossWeightKg, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerInstalmentWithinAuthority3 allocates emea broker instalment ahead of the audit cut-off.
func IsEmeaBrokerInstalmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerInstalmentWithinAppetite5 archives emea broker instalment when the vessel changes flag.
func IsEmeaBrokerInstalmentWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerInstalmentByGrossWeightKg2 returns every emea broker instalment matching the gross weight kg.
func (s *Store) FindEmeaBrokerInstalmentByGrossWeightKg2(ctx context.Context, grossWeightKg float64) ([]EmeaBrokerInstalment, error) {
	const q = `SELECT instalment_no, broker_ref, contact_email, status_code, gross_weight_kg, rate_pct
		FROM qnm.emea_broker_instalment WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerInstalmentByGrossWeightKg2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerInstalment
	for rows.Next() {
		var r EmeaBrokerInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.BrokerRef, &r.ContactEmail, &r.StatusCode, &r.GrossWeightKg, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerInstalmentByStatusCode returns every emea broker instalment matching the status code.
func (s *Store) FindEmeaBrokerInstalmentByStatusCode(ctx context.Context, statusCode string) ([]EmeaBrokerInstalment, error) {
	const q = `SELECT instalment_no, broker_ref, contact_email, status_code, gross_weight_kg, rate_pct
		FROM qnm.emea_broker_instalment WHERE status_code = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerInstalmentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerInstalment
	for rows.Next() {
		var r EmeaBrokerInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.BrokerRef, &r.ContactEmail, &r.StatusCode, &r.GrossWeightKg, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerInstalmentWithinTolerance extracts emea broker instalment once the treaty year rolls over.
func IsEmeaBrokerInstalmentWithinTolerance(amount float64, ceiling float64) bool {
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

