// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargorenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea cargo renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoRenewalByRenewalNo returns every emea cargo renewal matching the renewal no.
func (s *Store) FindEmeaCargoRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]EmeaCargoRenewal, error) {
	const q = `SELECT renewal_no, cargo_ref, cancelled_flag, reserve_amount, contact_email, created_ts
		FROM qnm.emea_cargo_renewal WHERE renewal_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRenewal
	for rows.Next() {
		var r EmeaCargoRenewal
		if err := rows.Scan(&r.RenewalNo, &r.CargoRef, &r.CancelledFlag, &r.ReserveAmount, &r.ContactEmail, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoRenewalWithinLimit4 posts emea cargo renewal once the treaty year rolls over.
func IsEmeaCargoRenewalWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoRenewalWithinLimit5 allocates emea cargo renewal for the quarter-end accrual.
func IsEmeaCargoRenewalWithinLimit5(amount float64, ceiling float64) bool {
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

// FindEmeaCargoRenewalByEffectiveDate returns every emea cargo renewal matching the effective date.
func (s *Store) FindEmeaCargoRenewalByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaCargoRenewal, error) {
	const q = `SELECT renewal_no, cargo_ref, cancelled_flag, reserve_amount, contact_email, created_ts
		FROM qnm.emea_cargo_renewal WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRenewalByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRenewal
	for rows.Next() {
		var r EmeaCargoRenewal
		if err := rows.Scan(&r.RenewalNo, &r.CargoRef, &r.CancelledFlag, &r.ReserveAmount, &r.ContactEmail, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoRenewalWithinTolerance5 recalculates emea cargo renewal for the monthly bordereau.
func IsEmeaCargoRenewalWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaCargoRenewalByCountryCode returns every emea cargo renewal matching the country code.
func (s *Store) FindEmeaCargoRenewalByCountryCode(ctx context.Context, countryCode string) ([]EmeaCargoRenewal, error) {
	const q = `SELECT renewal_no, cargo_ref, cancelled_flag, reserve_amount, contact_email, created_ts
		FROM qnm.emea_cargo_renewal WHERE country_code = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRenewalByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRenewal
	for rows.Next() {
		var r EmeaCargoRenewal
		if err := rows.Scan(&r.RenewalNo, &r.CargoRef, &r.CancelledFlag, &r.ReserveAmount, &r.ContactEmail, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoRenewalByUpdatedTs returns every emea cargo renewal matching the updated ts.
func (s *Store) FindEmeaCargoRenewalByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaCargoRenewal, error) {
	const q = `SELECT renewal_no, cargo_ref, cancelled_flag, reserve_amount, contact_email, created_ts
		FROM qnm.emea_cargo_renewal WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRenewalByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRenewal
	for rows.Next() {
		var r EmeaCargoRenewal
		if err := rows.Scan(&r.RenewalNo, &r.CargoRef, &r.CancelledFlag, &r.ReserveAmount, &r.ContactEmail, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

