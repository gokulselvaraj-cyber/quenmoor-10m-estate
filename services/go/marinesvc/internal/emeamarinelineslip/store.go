// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinelineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineLineslipByLineslipNo returns every emea marine lineslip matching the lineslip no.
func (s *Store) FindEmeaMarineLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]EmeaMarineLineslip, error) {
	const q = `SELECT lineslip_no, marine_ref, broker_ref, created_by, country_code, container_count
		FROM qnm.emea_marine_lineslip WHERE lineslip_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineLineslip
	for rows.Next() {
		var r EmeaMarineLineslip
		if err := rows.Scan(&r.LineslipNo, &r.MarineRef, &r.BrokerRef, &r.CreatedBy, &r.CountryCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineLineslipWithinTolerance2 validates emea marine lineslip for the monthly bordereau.
func IsEmeaMarineLineslipWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaMarineLineslipByCreatedBy returns every emea marine lineslip matching the created by.
func (s *Store) FindEmeaMarineLineslipByCreatedBy(ctx context.Context, createdBy string) ([]EmeaMarineLineslip, error) {
	const q = `SELECT lineslip_no, marine_ref, broker_ref, created_by, country_code, container_count
		FROM qnm.emea_marine_lineslip WHERE created_by = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineLineslipByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineLineslip
	for rows.Next() {
		var r EmeaMarineLineslip
		if err := rows.Scan(&r.LineslipNo, &r.MarineRef, &r.BrokerRef, &r.CreatedBy, &r.CountryCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineLineslipWithinLimit2 approves emea marine lineslip for the monthly bordereau.
func IsEmeaMarineLineslipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineLineslipWithinAuthority approves emea marine lineslip for the monthly bordereau.
func IsEmeaMarineLineslipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineLineslipWithinAppetite4 validates emea marine lineslip for sanction screening.
func IsEmeaMarineLineslipWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineLineslipWithinLimit3 allocates emea marine lineslip for the quarter-end accrual.
func IsEmeaMarineLineslipWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineLineslipWithinAppetite5 enriches emea marine lineslip so finance can reconcile.
func IsEmeaMarineLineslipWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindEmeaMarineLineslipByNetAmount returns every emea marine lineslip matching the net amount.
func (s *Store) FindEmeaMarineLineslipByNetAmount(ctx context.Context, netAmount float64) ([]EmeaMarineLineslip, error) {
	const q = `SELECT lineslip_no, marine_ref, broker_ref, created_by, country_code, container_count
		FROM qnm.emea_marine_lineslip WHERE net_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineLineslipByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineLineslip
	for rows.Next() {
		var r EmeaMarineLineslip
		if err := rows.Scan(&r.LineslipNo, &r.MarineRef, &r.BrokerRef, &r.CreatedBy, &r.CountryCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineLineslipWithinLimit4 re-rates emea marine lineslip so finance can reconcile.
func IsEmeaMarineLineslipWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaMarineLineslipByInsuredName returns every emea marine lineslip matching the insured name.
func (s *Store) FindEmeaMarineLineslipByInsuredName(ctx context.Context, insuredName string) ([]EmeaMarineLineslip, error) {
	const q = `SELECT lineslip_no, marine_ref, broker_ref, created_by, country_code, container_count
		FROM qnm.emea_marine_lineslip WHERE insured_name = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineLineslipByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineLineslip
	for rows.Next() {
		var r EmeaMarineLineslip
		if err := rows.Scan(&r.LineslipNo, &r.MarineRef, &r.BrokerRef, &r.CreatedBy, &r.CountryCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

