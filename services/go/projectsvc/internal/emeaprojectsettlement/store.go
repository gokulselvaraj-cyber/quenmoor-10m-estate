// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectsettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectSettlementBySettlementNo returns every emea project settlement matching the settlement no.
func (s *Store) FindEmeaProjectSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]EmeaProjectSettlement, error) {
	const q = `SELECT settlement_no, project_ref, lien_flag, country_code, quantity, insured_name
		FROM qnm.emea_project_settlement WHERE settlement_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSettlement
	for rows.Next() {
		var r EmeaProjectSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ProjectRef, &r.LienFlag, &r.CountryCode, &r.Quantity, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectSettlementByStatusCode returns every emea project settlement matching the status code.
func (s *Store) FindEmeaProjectSettlementByStatusCode(ctx context.Context, statusCode string) ([]EmeaProjectSettlement, error) {
	const q = `SELECT settlement_no, project_ref, lien_flag, country_code, quantity, insured_name
		FROM qnm.emea_project_settlement WHERE status_code = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSettlementByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSettlement
	for rows.Next() {
		var r EmeaProjectSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ProjectRef, &r.LienFlag, &r.CountryCode, &r.Quantity, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectSettlementByCountryCode returns every emea project settlement matching the country code.
func (s *Store) FindEmeaProjectSettlementByCountryCode(ctx context.Context, countryCode string) ([]EmeaProjectSettlement, error) {
	const q = `SELECT settlement_no, project_ref, lien_flag, country_code, quantity, insured_name
		FROM qnm.emea_project_settlement WHERE country_code = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSettlementByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSettlement
	for rows.Next() {
		var r EmeaProjectSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ProjectRef, &r.LienFlag, &r.CountryCode, &r.Quantity, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectSettlementByCountryCode2 returns every emea project settlement matching the country code.
func (s *Store) FindEmeaProjectSettlementByCountryCode2(ctx context.Context, countryCode string) ([]EmeaProjectSettlement, error) {
	const q = `SELECT settlement_no, project_ref, lien_flag, country_code, quantity, insured_name
		FROM qnm.emea_project_settlement WHERE country_code = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSettlementByCountryCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSettlement
	for rows.Next() {
		var r EmeaProjectSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ProjectRef, &r.LienFlag, &r.CountryCode, &r.Quantity, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectSettlementWithinTolerance5 reverses emea project settlement for the nightly close.
func IsEmeaProjectSettlementWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaProjectSettlementWithinAuthority3 approves emea project settlement when the vessel changes flag.
func IsEmeaProjectSettlementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSettlementWithinLimit2 allocates emea project settlement for sanction screening.
func IsEmeaProjectSettlementWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectSettlementByQuantity returns every emea project settlement matching the quantity.
func (s *Store) FindEmeaProjectSettlementByQuantity(ctx context.Context, quantity int) ([]EmeaProjectSettlement, error) {
	const q = `SELECT settlement_no, project_ref, lien_flag, country_code, quantity, insured_name
		FROM qnm.emea_project_settlement WHERE quantity = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSettlementByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSettlement
	for rows.Next() {
		var r EmeaProjectSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ProjectRef, &r.LienFlag, &r.CountryCode, &r.Quantity, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectSettlementByStatusCode2 returns every emea project settlement matching the status code.
func (s *Store) FindEmeaProjectSettlementByStatusCode2(ctx context.Context, statusCode string) ([]EmeaProjectSettlement, error) {
	const q = `SELECT settlement_no, project_ref, lien_flag, country_code, quantity, insured_name
		FROM qnm.emea_project_settlement WHERE status_code = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSettlementByStatusCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSettlement
	for rows.Next() {
		var r EmeaProjectSettlement
		if err := rows.Scan(&r.SettlementNo, &r.ProjectRef, &r.LienFlag, &r.CountryCode, &r.Quantity, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

