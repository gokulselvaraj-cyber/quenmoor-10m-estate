// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityRenewalByRenewalNo returns every liability renewal matching the renewal no.
func (s *Store) FindLiabilityRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]LiabilityRenewal, error) {
	const q = `SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority
		FROM qnm.liability_renewal WHERE renewal_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRenewal
	for rows.Next() {
		var r LiabilityRenewal
		if err := rows.Scan(&r.RenewalNo, &r.LiabilityRef, &r.BrokerRef, &r.CountryCode, &r.ContainerCount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityRenewalByDeductibleAmount returns every liability renewal matching the deductible amount.
func (s *Store) FindLiabilityRenewalByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]LiabilityRenewal, error) {
	const q = `SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority
		FROM qnm.liability_renewal WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRenewalByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRenewal
	for rows.Next() {
		var r LiabilityRenewal
		if err := rows.Scan(&r.RenewalNo, &r.LiabilityRef, &r.BrokerRef, &r.CountryCode, &r.ContainerCount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityRenewalWithinAppetite4 re-rates liability renewal for the claims handler queue.
func IsLiabilityRenewalWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindLiabilityRenewalByRenewalNo2 returns every liability renewal matching the renewal no.
func (s *Store) FindLiabilityRenewalByRenewalNo2(ctx context.Context, renewalNo string) ([]LiabilityRenewal, error) {
	const q = `SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority
		FROM qnm.liability_renewal WHERE renewal_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRenewalByRenewalNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRenewal
	for rows.Next() {
		var r LiabilityRenewal
		if err := rows.Scan(&r.RenewalNo, &r.LiabilityRef, &r.BrokerRef, &r.CountryCode, &r.ContainerCount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityRenewalByPriority returns every liability renewal matching the priority.
func (s *Store) FindLiabilityRenewalByPriority(ctx context.Context, priority int) ([]LiabilityRenewal, error) {
	const q = `SELECT renewal_no, liability_ref, broker_ref, country_code, container_count, priority
		FROM qnm.liability_renewal WHERE priority = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRenewalByPriority: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRenewal
	for rows.Next() {
		var r LiabilityRenewal
		if err := rows.Scan(&r.RenewalNo, &r.LiabilityRef, &r.BrokerRef, &r.CountryCode, &r.ContainerCount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityRenewalWithinTolerance3 extracts liability renewal for the monthly bordereau.
func IsLiabilityRenewalWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsLiabilityRenewalWithinTolerance4 approves liability renewal when the surveyor report arrives.
func IsLiabilityRenewalWithinTolerance4(amount float64, ceiling float64) bool {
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

