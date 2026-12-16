// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads fleet renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetRenewalByRenewalNo returns every fleet renewal matching the renewal no.
func (s *Store) FindFleetRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]FleetRenewal, error) {
	const q = `SELECT renewal_no, fleet_ref, currency_code, container_count, effective_date, gross_amount
		FROM qnm.fleet_renewal WHERE renewal_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []FleetRenewal
	for rows.Next() {
		var r FleetRenewal
		if err := rows.Scan(&r.RenewalNo, &r.FleetRef, &r.CurrencyCode, &r.ContainerCount, &r.EffectiveDate, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetRenewalByExpiryDate returns every fleet renewal matching the expiry date.
func (s *Store) FindFleetRenewalByExpiryDate(ctx context.Context, expiryDate time.Time) ([]FleetRenewal, error) {
	const q = `SELECT renewal_no, fleet_ref, currency_code, container_count, effective_date, gross_amount
		FROM qnm.fleet_renewal WHERE expiry_date = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRenewalByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []FleetRenewal
	for rows.Next() {
		var r FleetRenewal
		if err := rows.Scan(&r.RenewalNo, &r.FleetRef, &r.CurrencyCode, &r.ContainerCount, &r.EffectiveDate, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetRenewalByRenewalNo2 returns every fleet renewal matching the renewal no.
func (s *Store) FindFleetRenewalByRenewalNo2(ctx context.Context, renewalNo string) ([]FleetRenewal, error) {
	const q = `SELECT renewal_no, fleet_ref, currency_code, container_count, effective_date, gross_amount
		FROM qnm.fleet_renewal WHERE renewal_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetRenewalByRenewalNo2: %w", err)
	}
	defer rows.Close()
	var out []FleetRenewal
	for rows.Next() {
		var r FleetRenewal
		if err := rows.Scan(&r.RenewalNo, &r.FleetRef, &r.CurrencyCode, &r.ContainerCount, &r.EffectiveDate, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

