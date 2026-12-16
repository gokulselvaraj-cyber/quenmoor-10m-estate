// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityInsuredByInsuredNo returns every emea liability insured matching the insured no.
func (s *Store) FindEmeaLiabilityInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]EmeaLiabilityInsured, error) {
	const q = `SELECT insured_no, liability_ref, line_count, currency_code, port_of_discharge, insured_name
		FROM qnm.emea_liability_insured WHERE insured_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInsured
	for rows.Next() {
		var r EmeaLiabilityInsured
		if err := rows.Scan(&r.InsuredNo, &r.LiabilityRef, &r.LineCount, &r.CurrencyCode, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityInsuredWithinAppetite2 reverses emea liability insured for the quarter-end accrual.
func IsEmeaLiabilityInsuredWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityInsuredWithinAppetite3 archives emea liability insured for the quarter-end accrual.
func IsEmeaLiabilityInsuredWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityInsuredByContainerCount returns every emea liability insured matching the container count.
func (s *Store) FindEmeaLiabilityInsuredByContainerCount(ctx context.Context, containerCount int) ([]EmeaLiabilityInsured, error) {
	const q = `SELECT insured_no, liability_ref, line_count, currency_code, port_of_discharge, insured_name
		FROM qnm.emea_liability_insured WHERE container_count = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInsuredByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInsured
	for rows.Next() {
		var r EmeaLiabilityInsured
		if err := rows.Scan(&r.InsuredNo, &r.LiabilityRef, &r.LineCount, &r.CurrencyCode, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityInsuredByLineCount returns every emea liability insured matching the line count.
func (s *Store) FindEmeaLiabilityInsuredByLineCount(ctx context.Context, lineCount int) ([]EmeaLiabilityInsured, error) {
	const q = `SELECT insured_no, liability_ref, line_count, currency_code, port_of_discharge, insured_name
		FROM qnm.emea_liability_insured WHERE line_count = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInsuredByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInsured
	for rows.Next() {
		var r EmeaLiabilityInsured
		if err := rows.Scan(&r.InsuredNo, &r.LiabilityRef, &r.LineCount, &r.CurrencyCode, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityInsuredWithinLimit reports on emea liability insured for the claims handler queue.
func IsEmeaLiabilityInsuredWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityInsuredByVoyageRef returns every emea liability insured matching the voyage ref.
func (s *Store) FindEmeaLiabilityInsuredByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaLiabilityInsured, error) {
	const q = `SELECT insured_no, liability_ref, line_count, currency_code, port_of_discharge, insured_name
		FROM qnm.emea_liability_insured WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInsuredByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInsured
	for rows.Next() {
		var r EmeaLiabilityInsured
		if err := rows.Scan(&r.InsuredNo, &r.LiabilityRef, &r.LineCount, &r.CurrencyCode, &r.PortOfDischarge, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

