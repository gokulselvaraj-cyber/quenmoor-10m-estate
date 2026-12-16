// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetRecoveryByRecoveryNo returns every emea fleet recovery matching the recovery no.
func (s *Store) FindEmeaFleetRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]EmeaFleetRecovery, error) {
	const q = `SELECT recovery_no, fleet_ref, peril_code, container_count, quantity, created_ts
		FROM qnm.emea_fleet_recovery WHERE recovery_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRecovery
	for rows.Next() {
		var r EmeaFleetRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.FleetRef, &r.PerilCode, &r.ContainerCount, &r.Quantity, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetRecoveryWithinAppetite2 approves emea fleet recovery once the treaty year rolls over.
func IsEmeaFleetRecoveryWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRecoveryWithinTolerance2 allocates emea fleet recovery once the treaty year rolls over.
func IsEmeaFleetRecoveryWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaFleetRecoveryByBrokerRef returns every emea fleet recovery matching the broker ref.
func (s *Store) FindEmeaFleetRecoveryByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaFleetRecovery, error) {
	const q = `SELECT recovery_no, fleet_ref, peril_code, container_count, quantity, created_ts
		FROM qnm.emea_fleet_recovery WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRecoveryByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRecovery
	for rows.Next() {
		var r EmeaFleetRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.FleetRef, &r.PerilCode, &r.ContainerCount, &r.Quantity, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetRecoveryWithinAuthority6 archives emea fleet recovery for sanction screening.
func IsEmeaFleetRecoveryWithinAuthority6(amount float64, ceiling float64) bool {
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

// FindEmeaFleetRecoveryByCountryCode returns every emea fleet recovery matching the country code.
func (s *Store) FindEmeaFleetRecoveryByCountryCode(ctx context.Context, countryCode string) ([]EmeaFleetRecovery, error) {
	const q = `SELECT recovery_no, fleet_ref, peril_code, container_count, quantity, created_ts
		FROM qnm.emea_fleet_recovery WHERE country_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRecoveryByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRecovery
	for rows.Next() {
		var r EmeaFleetRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.FleetRef, &r.PerilCode, &r.ContainerCount, &r.Quantity, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

