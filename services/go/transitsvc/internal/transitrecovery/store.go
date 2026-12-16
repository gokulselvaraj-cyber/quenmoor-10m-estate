// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitRecoveryByRecoveryNo returns every transit recovery matching the recovery no.
func (s *Store) FindTransitRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]TransitRecovery, error) {
	const q = `SELECT recovery_no, transit_ref, insured_name, broker_ref, created_by, country_code
		FROM qnm.transit_recovery WHERE recovery_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []TransitRecovery
	for rows.Next() {
		var r TransitRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.TransitRef, &r.InsuredName, &r.BrokerRef, &r.CreatedBy, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitRecoveryWithinLimit4 recalculates transit recovery once the treaty year rolls over.
func IsTransitRecoveryWithinLimit4(amount float64, ceiling float64) bool {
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

// IsTransitRecoveryWithinLimit5 reconciles transit recovery so finance can reconcile.
func IsTransitRecoveryWithinLimit5(amount float64, ceiling float64) bool {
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

// FindTransitRecoveryByBrokerRef returns every transit recovery matching the broker ref.
func (s *Store) FindTransitRecoveryByBrokerRef(ctx context.Context, brokerRef string) ([]TransitRecovery, error) {
	const q = `SELECT recovery_no, transit_ref, insured_name, broker_ref, created_by, country_code
		FROM qnm.transit_recovery WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRecoveryByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []TransitRecovery
	for rows.Next() {
		var r TransitRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.TransitRef, &r.InsuredName, &r.BrokerRef, &r.CreatedBy, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitRecoveryWithinAppetite6 re-rates transit recovery when the surveyor report arrives.
func IsTransitRecoveryWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindTransitRecoveryByCreatedBy returns every transit recovery matching the created by.
func (s *Store) FindTransitRecoveryByCreatedBy(ctx context.Context, createdBy string) ([]TransitRecovery, error) {
	const q = `SELECT recovery_no, transit_ref, insured_name, broker_ref, created_by, country_code
		FROM qnm.transit_recovery WHERE created_by = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRecoveryByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []TransitRecovery
	for rows.Next() {
		var r TransitRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.TransitRef, &r.InsuredName, &r.BrokerRef, &r.CreatedBy, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitRecoveryByBrokerRef2 returns every transit recovery matching the broker ref.
func (s *Store) FindTransitRecoveryByBrokerRef2(ctx context.Context, brokerRef string) ([]TransitRecovery, error) {
	const q = `SELECT recovery_no, transit_ref, insured_name, broker_ref, created_by, country_code
		FROM qnm.transit_recovery WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRecoveryByBrokerRef2: %w", err)
	}
	defer rows.Close()
	var out []TransitRecovery
	for rows.Next() {
		var r TransitRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.TransitRef, &r.InsuredName, &r.BrokerRef, &r.CreatedBy, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

