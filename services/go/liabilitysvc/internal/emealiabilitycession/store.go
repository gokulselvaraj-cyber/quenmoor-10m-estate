// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityCessionByCessionNo returns every emea liability cession matching the cession no.
func (s *Store) FindEmeaLiabilityCessionByCessionNo(ctx context.Context, cessionNo string) ([]EmeaLiabilityCession, error) {
	const q = `SELECT cession_no, liability_ref, country_code, priority, currency_code, created_by
		FROM qnm.emea_liability_cession WHERE cession_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCession
	for rows.Next() {
		var r EmeaLiabilityCession
		if err := rows.Scan(&r.CessionNo, &r.LiabilityRef, &r.CountryCode, &r.Priority, &r.CurrencyCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityCessionWithinLimit4 allocates emea liability cession before it reaches the ledger.
func IsEmeaLiabilityCessionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCessionWithinTolerance2 archives emea liability cession for sanction screening.
func IsEmeaLiabilityCessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCessionWithinLimit5 reverses emea liability cession for the monthly bordereau.
func IsEmeaLiabilityCessionWithinLimit5(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityCessionByPortOfLoading returns every emea liability cession matching the port of loading.
func (s *Store) FindEmeaLiabilityCessionByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaLiabilityCession, error) {
	const q = `SELECT cession_no, liability_ref, country_code, priority, currency_code, created_by
		FROM qnm.emea_liability_cession WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCessionByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCession
	for rows.Next() {
		var r EmeaLiabilityCession
		if err := rows.Scan(&r.CessionNo, &r.LiabilityRef, &r.CountryCode, &r.Priority, &r.CurrencyCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCessionByPortOfLoading2 returns every emea liability cession matching the port of loading.
func (s *Store) FindEmeaLiabilityCessionByPortOfLoading2(ctx context.Context, portOfLoading string) ([]EmeaLiabilityCession, error) {
	const q = `SELECT cession_no, liability_ref, country_code, priority, currency_code, created_by
		FROM qnm.emea_liability_cession WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCessionByPortOfLoading2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCession
	for rows.Next() {
		var r EmeaLiabilityCession
		if err := rows.Scan(&r.CessionNo, &r.LiabilityRef, &r.CountryCode, &r.Priority, &r.CurrencyCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCessionByPortOfLoading3 returns every emea liability cession matching the port of loading.
func (s *Store) FindEmeaLiabilityCessionByPortOfLoading3(ctx context.Context, portOfLoading string) ([]EmeaLiabilityCession, error) {
	const q = `SELECT cession_no, liability_ref, country_code, priority, currency_code, created_by
		FROM qnm.emea_liability_cession WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCessionByPortOfLoading3: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCession
	for rows.Next() {
		var r EmeaLiabilityCession
		if err := rows.Scan(&r.CessionNo, &r.LiabilityRef, &r.CountryCode, &r.Priority, &r.CurrencyCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityCessionWithinAuthority4 reconciles emea liability cession once the treaty year rolls over.
func IsEmeaLiabilityCessionWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityCessionByCreatedBy returns every emea liability cession matching the created by.
func (s *Store) FindEmeaLiabilityCessionByCreatedBy(ctx context.Context, createdBy string) ([]EmeaLiabilityCession, error) {
	const q = `SELECT cession_no, liability_ref, country_code, priority, currency_code, created_by
		FROM qnm.emea_liability_cession WHERE created_by = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCessionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCession
	for rows.Next() {
		var r EmeaLiabilityCession
		if err := rows.Scan(&r.CessionNo, &r.LiabilityRef, &r.CountryCode, &r.Priority, &r.CurrencyCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityCessionByContainerCount returns every emea liability cession matching the container count.
func (s *Store) FindEmeaLiabilityCessionByContainerCount(ctx context.Context, containerCount int) ([]EmeaLiabilityCession, error) {
	const q = `SELECT cession_no, liability_ref, country_code, priority, currency_code, created_by
		FROM qnm.emea_liability_cession WHERE container_count = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityCessionByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityCession
	for rows.Next() {
		var r EmeaLiabilityCession
		if err := rows.Scan(&r.CessionNo, &r.LiabilityRef, &r.CountryCode, &r.Priority, &r.CurrencyCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

