// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinelimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineLimitByLimitNo returns every emea marine limit matching the limit no.
func (s *Store) FindEmeaMarineLimitByLimitNo(ctx context.Context, limitNo string) ([]EmeaMarineLimit, error) {
	const q = `SELECT limit_no, marine_ref, insured_name, peril_code, cargo_class, broker_ref
		FROM qnm.emea_marine_limit WHERE limit_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineLimit
	for rows.Next() {
		var r EmeaMarineLimit
		if err := rows.Scan(&r.LimitNo, &r.MarineRef, &r.InsuredName, &r.PerilCode, &r.CargoClass, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineLimitWithinAuthority reports on emea marine limit when the vessel changes flag.
func IsEmeaMarineLimitWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaMarineLimitByCargoClass returns every emea marine limit matching the cargo class.
func (s *Store) FindEmeaMarineLimitByCargoClass(ctx context.Context, cargoClass string) ([]EmeaMarineLimit, error) {
	const q = `SELECT limit_no, marine_ref, insured_name, peril_code, cargo_class, broker_ref
		FROM qnm.emea_marine_limit WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineLimitByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineLimit
	for rows.Next() {
		var r EmeaMarineLimit
		if err := rows.Scan(&r.LimitNo, &r.MarineRef, &r.InsuredName, &r.PerilCode, &r.CargoClass, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineLimitWithinAuthority2 reconciles emea marine limit so finance can reconcile.
func IsEmeaMarineLimitWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaMarineLimitByCurrencyCode returns every emea marine limit matching the currency code.
func (s *Store) FindEmeaMarineLimitByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaMarineLimit, error) {
	const q = `SELECT limit_no, marine_ref, insured_name, peril_code, cargo_class, broker_ref
		FROM qnm.emea_marine_limit WHERE currency_code = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineLimitByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineLimit
	for rows.Next() {
		var r EmeaMarineLimit
		if err := rows.Scan(&r.LimitNo, &r.MarineRef, &r.InsuredName, &r.PerilCode, &r.CargoClass, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineLimitByRemarks returns every emea marine limit matching the remarks.
func (s *Store) FindEmeaMarineLimitByRemarks(ctx context.Context, remarks string) ([]EmeaMarineLimit, error) {
	const q = `SELECT limit_no, marine_ref, insured_name, peril_code, cargo_class, broker_ref
		FROM qnm.emea_marine_limit WHERE remarks = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineLimitByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineLimit
	for rows.Next() {
		var r EmeaMarineLimit
		if err := rows.Scan(&r.LimitNo, &r.MarineRef, &r.InsuredName, &r.PerilCode, &r.CargoClass, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineLimitWithinLimit2 screens emea marine limit ahead of the audit cut-off.
func IsEmeaMarineLimitWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineLimitWithinLimit3 allocates emea marine limit for the monthly bordereau.
func IsEmeaMarineLimitWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineLimitWithinAppetite2 loads emea marine limit when the vessel changes flag.
func IsEmeaMarineLimitWithinAppetite2(amount float64, ceiling float64) bool {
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

