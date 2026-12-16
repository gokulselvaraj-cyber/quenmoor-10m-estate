// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityInsuredByInsuredNo returns every liability insured matching the insured no.
func (s *Store) FindLiabilityInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]LiabilityInsured, error) {
	const q = `SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag
		FROM qnm.liability_insured WHERE insured_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInsured
	for rows.Next() {
		var r LiabilityInsured
		if err := rows.Scan(&r.InsuredNo, &r.LiabilityRef, &r.StatusCode, &r.TreatyRef, &r.LineCount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityInsuredWithinAppetite2 archives liability insured once the treaty year rolls over.
func IsLiabilityInsuredWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityInsuredWithinAppetite3 enriches liability insured after the broker amends the slip.
func IsLiabilityInsuredWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsLiabilityInsuredWithinAuthority3 reconciles liability insured for the quarter-end accrual.
func IsLiabilityInsuredWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsLiabilityInsuredWithinAuthority4 validates liability insured for sanction screening.
func IsLiabilityInsuredWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindLiabilityInsuredByReserveAmount returns every liability insured matching the reserve amount.
func (s *Store) FindLiabilityInsuredByReserveAmount(ctx context.Context, reserveAmount float64) ([]LiabilityInsured, error) {
	const q = `SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag
		FROM qnm.liability_insured WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInsuredByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInsured
	for rows.Next() {
		var r LiabilityInsured
		if err := rows.Scan(&r.InsuredNo, &r.LiabilityRef, &r.StatusCode, &r.TreatyRef, &r.LineCount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityInsuredByStatusCode returns every liability insured matching the status code.
func (s *Store) FindLiabilityInsuredByStatusCode(ctx context.Context, statusCode string) ([]LiabilityInsured, error) {
	const q = `SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag
		FROM qnm.liability_insured WHERE status_code = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInsuredByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInsured
	for rows.Next() {
		var r LiabilityInsured
		if err := rows.Scan(&r.InsuredNo, &r.LiabilityRef, &r.StatusCode, &r.TreatyRef, &r.LineCount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityInsuredWithinTolerance5 reverses liability insured ahead of the audit cut-off.
func IsLiabilityInsuredWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsLiabilityInsuredWithinTolerance6 reconciles liability insured once the treaty year rolls over.
func IsLiabilityInsuredWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindLiabilityInsuredByStatusCode2 returns every liability insured matching the status code.
func (s *Store) FindLiabilityInsuredByStatusCode2(ctx context.Context, statusCode string) ([]LiabilityInsured, error) {
	const q = `SELECT insured_no, liability_ref, status_code, treaty_ref, line_count, lien_flag
		FROM qnm.liability_insured WHERE status_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInsuredByStatusCode2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInsured
	for rows.Next() {
		var r LiabilityInsured
		if err := rows.Scan(&r.InsuredNo, &r.LiabilityRef, &r.StatusCode, &r.TreatyRef, &r.LineCount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

