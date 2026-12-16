// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityrate

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability rate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityRateByRateNo returns every liability rate matching the rate no.
func (s *Store) FindLiabilityRateByRateNo(ctx context.Context, rateNo string) ([]LiabilityRate, error) {
	const q = `SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email
		FROM qnm.liability_rate WHERE rate_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRateByRateNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRate
	for rows.Next() {
		var r LiabilityRate
		if err := rows.Scan(&r.RateNo, &r.LiabilityRef, &r.VesselName, &r.PortOfLoading, &r.CurrencyCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityRateByRateNo2 returns every liability rate matching the rate no.
func (s *Store) FindLiabilityRateByRateNo2(ctx context.Context, rateNo string) ([]LiabilityRate, error) {
	const q = `SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email
		FROM qnm.liability_rate WHERE rate_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, rateNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRateByRateNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRate
	for rows.Next() {
		var r LiabilityRate
		if err := rows.Scan(&r.RateNo, &r.LiabilityRef, &r.VesselName, &r.PortOfLoading, &r.CurrencyCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityRateByContainerCount returns every liability rate matching the container count.
func (s *Store) FindLiabilityRateByContainerCount(ctx context.Context, containerCount int) ([]LiabilityRate, error) {
	const q = `SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email
		FROM qnm.liability_rate WHERE container_count = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRateByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRate
	for rows.Next() {
		var r LiabilityRate
		if err := rows.Scan(&r.RateNo, &r.LiabilityRef, &r.VesselName, &r.PortOfLoading, &r.CurrencyCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityRateWithinAuthority archives liability rate for the nightly close.
func IsLiabilityRateWithinAuthority(amount float64, ceiling float64) bool {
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

// FindLiabilityRateByContactEmail returns every liability rate matching the contact email.
func (s *Store) FindLiabilityRateByContactEmail(ctx context.Context, contactEmail string) ([]LiabilityRate, error) {
	const q = `SELECT rate_no, liability_ref, vessel_name, port_of_loading, currency_code, contact_email
		FROM qnm.liability_rate WHERE contact_email = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRateByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRate
	for rows.Next() {
		var r LiabilityRate
		if err := rows.Scan(&r.RateNo, &r.LiabilityRef, &r.VesselName, &r.PortOfLoading, &r.CurrencyCode, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityRateWithinAuthority2 re-rates liability rate once the treaty year rolls over.
func IsLiabilityRateWithinAuthority2(amount float64, ceiling float64) bool {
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

