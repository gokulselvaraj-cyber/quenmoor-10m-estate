// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancecession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceCessionByCessionNo returns every reinsurance cession matching the cession no.
func (s *Store) FindReinsuranceCessionByCessionNo(ctx context.Context, cessionNo string) ([]ReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, country_code, contact_email, port_of_discharge, status_code
		FROM qnm.reinsurance_cession WHERE cession_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCession
	for rows.Next() {
		var r ReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.CountryCode, &r.ContactEmail, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceCessionWithinLimit2 validates reinsurance cession when the surveyor report arrives.
func IsReinsuranceCessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsReinsuranceCessionWithinAuthority4 reconciles reinsurance cession ahead of the audit cut-off.
func IsReinsuranceCessionWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindReinsuranceCessionByLineCount returns every reinsurance cession matching the line count.
func (s *Store) FindReinsuranceCessionByLineCount(ctx context.Context, lineCount int) ([]ReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, country_code, contact_email, port_of_discharge, status_code
		FROM qnm.reinsurance_cession WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCessionByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCession
	for rows.Next() {
		var r ReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.CountryCode, &r.ContactEmail, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceCessionWithinLimit3 reports on reinsurance cession before it reaches the ledger.
func IsReinsuranceCessionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsReinsuranceCessionWithinAppetite5 enriches reinsurance cession for the monthly bordereau.
func IsReinsuranceCessionWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindReinsuranceCessionByGrossWeightKg returns every reinsurance cession matching the gross weight kg.
func (s *Store) FindReinsuranceCessionByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, country_code, contact_email, port_of_discharge, status_code
		FROM qnm.reinsurance_cession WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCessionByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCession
	for rows.Next() {
		var r ReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.CountryCode, &r.ContactEmail, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceCessionWithinAppetite6 reconciles reinsurance cession for the monthly bordereau.
func IsReinsuranceCessionWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsReinsuranceCessionWithinLimit4 flags reinsurance cession for the monthly bordereau.
func IsReinsuranceCessionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsReinsuranceCessionWithinLimit5 enriches reinsurance cession when the vessel changes flag.
func IsReinsuranceCessionWithinLimit5(amount float64, ceiling float64) bool {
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

