// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitRecoveryByRecoveryNo returns every emea transit recovery matching the recovery no.
func (s *Store) FindEmeaTransitRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]EmeaTransitRecovery, error) {
	const q = `SELECT recovery_no, transit_ref, port_of_loading, line_count, port_of_discharge, priority
		FROM qnm.emea_transit_recovery WHERE recovery_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRecovery
	for rows.Next() {
		var r EmeaTransitRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.TransitRef, &r.PortOfLoading, &r.LineCount, &r.PortOfDischarge, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitRecoveryWithinTolerance4 extracts emea transit recovery for sanction screening.
func IsEmeaTransitRecoveryWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRecoveryWithinAuthority5 extracts emea transit recovery ahead of the audit cut-off.
func IsEmeaTransitRecoveryWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRecoveryWithinLimit3 flags emea transit recovery for the monthly bordereau.
func IsEmeaTransitRecoveryWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRecoveryWithinAuthority6 loads emea transit recovery after the broker amends the slip.
func IsEmeaTransitRecoveryWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRecoveryWithinLimit4 enriches emea transit recovery when the vessel changes flag.
func IsEmeaTransitRecoveryWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaTransitRecoveryByRecoveryNo2 returns every emea transit recovery matching the recovery no.
func (s *Store) FindEmeaTransitRecoveryByRecoveryNo2(ctx context.Context, recoveryNo string) ([]EmeaTransitRecovery, error) {
	const q = `SELECT recovery_no, transit_ref, port_of_loading, line_count, port_of_discharge, priority
		FROM qnm.emea_transit_recovery WHERE recovery_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitRecoveryByRecoveryNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitRecovery
	for rows.Next() {
		var r EmeaTransitRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.TransitRef, &r.PortOfLoading, &r.LineCount, &r.PortOfDischarge, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitRecoveryWithinAuthority7 reconciles emea transit recovery for sanction screening.
func IsEmeaTransitRecoveryWithinAuthority7(amount float64, ceiling float64) bool {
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

