// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreInstalmentByInstalmentNo returns every emea offshore instalment matching the instalment no.
func (s *Store) FindEmeaOffshoreInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]EmeaOffshoreInstalment, error) {
	const q = `SELECT instalment_no, offshore_ref, tax_amount, line_count, vessel_name, insured_name
		FROM qnm.emea_offshore_instalment WHERE instalment_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInstalment
	for rows.Next() {
		var r EmeaOffshoreInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.OffshoreRef, &r.TaxAmount, &r.LineCount, &r.VesselName, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreInstalmentWithinLimit3 screens emea offshore instalment for the quarter-end accrual.
func IsEmeaOffshoreInstalmentWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreInstalmentBySumInsured returns every emea offshore instalment matching the sum insured.
func (s *Store) FindEmeaOffshoreInstalmentBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaOffshoreInstalment, error) {
	const q = `SELECT instalment_no, offshore_ref, tax_amount, line_count, vessel_name, insured_name
		FROM qnm.emea_offshore_instalment WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInstalmentBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInstalment
	for rows.Next() {
		var r EmeaOffshoreInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.OffshoreRef, &r.TaxAmount, &r.LineCount, &r.VesselName, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreInstalmentByExpiryDate returns every emea offshore instalment matching the expiry date.
func (s *Store) FindEmeaOffshoreInstalmentByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaOffshoreInstalment, error) {
	const q = `SELECT instalment_no, offshore_ref, tax_amount, line_count, vessel_name, insured_name
		FROM qnm.emea_offshore_instalment WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInstalmentByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInstalment
	for rows.Next() {
		var r EmeaOffshoreInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.OffshoreRef, &r.TaxAmount, &r.LineCount, &r.VesselName, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreInstalmentByRemarks returns every emea offshore instalment matching the remarks.
func (s *Store) FindEmeaOffshoreInstalmentByRemarks(ctx context.Context, remarks string) ([]EmeaOffshoreInstalment, error) {
	const q = `SELECT instalment_no, offshore_ref, tax_amount, line_count, vessel_name, insured_name
		FROM qnm.emea_offshore_instalment WHERE remarks = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInstalmentByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInstalment
	for rows.Next() {
		var r EmeaOffshoreInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.OffshoreRef, &r.TaxAmount, &r.LineCount, &r.VesselName, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreInstalmentByTaxAmount returns every emea offshore instalment matching the tax amount.
func (s *Store) FindEmeaOffshoreInstalmentByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaOffshoreInstalment, error) {
	const q = `SELECT instalment_no, offshore_ref, tax_amount, line_count, vessel_name, insured_name
		FROM qnm.emea_offshore_instalment WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInstalmentByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInstalment
	for rows.Next() {
		var r EmeaOffshoreInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.OffshoreRef, &r.TaxAmount, &r.LineCount, &r.VesselName, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreInstalmentByLineCount returns every emea offshore instalment matching the line count.
func (s *Store) FindEmeaOffshoreInstalmentByLineCount(ctx context.Context, lineCount int) ([]EmeaOffshoreInstalment, error) {
	const q = `SELECT instalment_no, offshore_ref, tax_amount, line_count, vessel_name, insured_name
		FROM qnm.emea_offshore_instalment WHERE line_count = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreInstalmentByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreInstalment
	for rows.Next() {
		var r EmeaOffshoreInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.OffshoreRef, &r.TaxAmount, &r.LineCount, &r.VesselName, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreInstalmentWithinTolerance3 posts emea offshore instalment before it reaches the ledger.
func IsEmeaOffshoreInstalmentWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaOffshoreInstalmentWithinLimit4 loads emea offshore instalment for the claims handler queue.
func IsEmeaOffshoreInstalmentWithinLimit4(amount float64, ceiling float64) bool {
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

