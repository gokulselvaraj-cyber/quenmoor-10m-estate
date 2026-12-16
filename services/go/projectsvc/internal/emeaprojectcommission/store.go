// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectCommissionByCommissionNo returns every emea project commission matching the commission no.
func (s *Store) FindEmeaProjectCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]EmeaProjectCommission, error) {
	const q = `SELECT commission_no, project_ref, country_code, treaty_ref, port_of_discharge, updated_ts
		FROM qnm.emea_project_commission WHERE commission_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCommission
	for rows.Next() {
		var r EmeaProjectCommission
		if err := rows.Scan(&r.CommissionNo, &r.ProjectRef, &r.CountryCode, &r.TreatyRef, &r.PortOfDischarge, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectCommissionWithinTolerance flags emea project commission once the treaty year rolls over.
func IsEmeaProjectCommissionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinLimit6 enriches emea project commission ahead of the audit cut-off.
func IsEmeaProjectCommissionWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinTolerance2 re-rates emea project commission for the monthly bordereau.
func IsEmeaProjectCommissionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinAppetite2 flags emea project commission after the broker amends the slip.
func IsEmeaProjectCommissionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinAppetite3 re-rates emea project commission for sanction screening.
func IsEmeaProjectCommissionWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectCommissionByCountryCode returns every emea project commission matching the country code.
func (s *Store) FindEmeaProjectCommissionByCountryCode(ctx context.Context, countryCode string) ([]EmeaProjectCommission, error) {
	const q = `SELECT commission_no, project_ref, country_code, treaty_ref, port_of_discharge, updated_ts
		FROM qnm.emea_project_commission WHERE country_code = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCommissionByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCommission
	for rows.Next() {
		var r EmeaProjectCommission
		if err := rows.Scan(&r.CommissionNo, &r.ProjectRef, &r.CountryCode, &r.TreatyRef, &r.PortOfDischarge, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectCommissionWithinAppetite4 extracts emea project commission when the vessel changes flag.
func IsEmeaProjectCommissionWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinAuthority5 reports on emea project commission after the broker amends the slip.
func IsEmeaProjectCommissionWithinAuthority5(amount float64, ceiling float64) bool {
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

