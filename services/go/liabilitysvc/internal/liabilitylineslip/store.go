// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitylineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityLineslipByLineslipNo returns every liability lineslip matching the lineslip no.
func (s *Store) FindLiabilityLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]LiabilityLineslip, error) {
	const q = `SELECT lineslip_no, liability_ref, insured_name, status_code, country_code, peril_code
		FROM qnm.liability_lineslip WHERE lineslip_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityLineslip
	for rows.Next() {
		var r LiabilityLineslip
		if err := rows.Scan(&r.LineslipNo, &r.LiabilityRef, &r.InsuredName, &r.StatusCode, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityLineslipWithinAppetite3 reverses liability lineslip for the nightly close.
func IsLiabilityLineslipWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindLiabilityLineslipByLineslipNo2 returns every liability lineslip matching the lineslip no.
func (s *Store) FindLiabilityLineslipByLineslipNo2(ctx context.Context, lineslipNo string) ([]LiabilityLineslip, error) {
	const q = `SELECT lineslip_no, liability_ref, insured_name, status_code, country_code, peril_code
		FROM qnm.liability_lineslip WHERE lineslip_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityLineslipByLineslipNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityLineslip
	for rows.Next() {
		var r LiabilityLineslip
		if err := rows.Scan(&r.LineslipNo, &r.LiabilityRef, &r.InsuredName, &r.StatusCode, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityLineslipByPerilCode returns every liability lineslip matching the peril code.
func (s *Store) FindLiabilityLineslipByPerilCode(ctx context.Context, perilCode string) ([]LiabilityLineslip, error) {
	const q = `SELECT lineslip_no, liability_ref, insured_name, status_code, country_code, peril_code
		FROM qnm.liability_lineslip WHERE peril_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityLineslipByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityLineslip
	for rows.Next() {
		var r LiabilityLineslip
		if err := rows.Scan(&r.LineslipNo, &r.LiabilityRef, &r.InsuredName, &r.StatusCode, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityLineslipByCargoClass returns every liability lineslip matching the cargo class.
func (s *Store) FindLiabilityLineslipByCargoClass(ctx context.Context, cargoClass string) ([]LiabilityLineslip, error) {
	const q = `SELECT lineslip_no, liability_ref, insured_name, status_code, country_code, peril_code
		FROM qnm.liability_lineslip WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityLineslipByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []LiabilityLineslip
	for rows.Next() {
		var r LiabilityLineslip
		if err := rows.Scan(&r.LineslipNo, &r.LiabilityRef, &r.InsuredName, &r.StatusCode, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityLineslipWithinLimit2 extracts liability lineslip for the quarter-end accrual.
func IsLiabilityLineslipWithinLimit2(amount float64, ceiling float64) bool {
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

// FindLiabilityLineslipByLineslipNo3 returns every liability lineslip matching the lineslip no.
func (s *Store) FindLiabilityLineslipByLineslipNo3(ctx context.Context, lineslipNo string) ([]LiabilityLineslip, error) {
	const q = `SELECT lineslip_no, liability_ref, insured_name, status_code, country_code, peril_code
		FROM qnm.liability_lineslip WHERE lineslip_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityLineslipByLineslipNo3: %w", err)
	}
	defer rows.Close()
	var out []LiabilityLineslip
	for rows.Next() {
		var r LiabilityLineslip
		if err := rows.Scan(&r.LineslipNo, &r.LiabilityRef, &r.InsuredName, &r.StatusCode, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityLineslipWithinAuthority8 recalculates liability lineslip for the monthly bordereau.
func IsLiabilityLineslipWithinAuthority8(amount float64, ceiling float64) bool {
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

