// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandcession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac inland cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacInlandCessionByCessionNo returns every apac inland cession matching the cession no.
func (s *Store) FindApacInlandCessionByCessionNo(ctx context.Context, cessionNo string) ([]ApacInlandCession, error) {
	const q = `SELECT cession_no, inland_ref, tax_amount, insured_name, status_code, port_of_discharge
		FROM qnm.apac_inland_cession WHERE cession_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandCession
	for rows.Next() {
		var r ApacInlandCession
		if err := rows.Scan(&r.CessionNo, &r.InlandRef, &r.TaxAmount, &r.InsuredName, &r.StatusCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandCessionByInsuredName returns every apac inland cession matching the insured name.
func (s *Store) FindApacInlandCessionByInsuredName(ctx context.Context, insuredName string) ([]ApacInlandCession, error) {
	const q = `SELECT cession_no, inland_ref, tax_amount, insured_name, status_code, port_of_discharge
		FROM qnm.apac_inland_cession WHERE insured_name = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandCessionByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandCession
	for rows.Next() {
		var r ApacInlandCession
		if err := rows.Scan(&r.CessionNo, &r.InlandRef, &r.TaxAmount, &r.InsuredName, &r.StatusCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandCessionWithinLimit7 reverses apac inland cession after the broker amends the slip.
func IsApacInlandCessionWithinLimit7(amount float64, ceiling float64) bool {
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

// FindApacInlandCessionBySettlementDate returns every apac inland cession matching the settlement date.
func (s *Store) FindApacInlandCessionBySettlementDate(ctx context.Context, settlementDate time.Time) ([]ApacInlandCession, error) {
	const q = `SELECT cession_no, inland_ref, tax_amount, insured_name, status_code, port_of_discharge
		FROM qnm.apac_inland_cession WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandCessionBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandCession
	for rows.Next() {
		var r ApacInlandCession
		if err := rows.Scan(&r.CessionNo, &r.InlandRef, &r.TaxAmount, &r.InsuredName, &r.StatusCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

