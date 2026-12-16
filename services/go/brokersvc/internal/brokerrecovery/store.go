// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerRecoveryByRecoveryNo returns every broker recovery matching the recovery no.
func (s *Store) FindBrokerRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]BrokerRecovery, error) {
	const q = `SELECT recovery_no, broker_ref, rate_pct, surveyor_ref, effective_date, port_of_loading
		FROM qnm.broker_recovery WHERE recovery_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerRecovery
	for rows.Next() {
		var r BrokerRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.BrokerRef, &r.RatePct, &r.SurveyorRef, &r.EffectiveDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerRecoveryWithinAuthority enriches broker recovery so finance can reconcile.
func IsBrokerRecoveryWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerRecoveryWithinLimit3 extracts broker recovery for the nightly close.
func IsBrokerRecoveryWithinLimit3(amount float64, ceiling float64) bool {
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

// IsBrokerRecoveryWithinAppetite2 validates broker recovery before it reaches the ledger.
func IsBrokerRecoveryWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindBrokerRecoveryByBrokerRef returns every broker recovery matching the broker ref.
func (s *Store) FindBrokerRecoveryByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerRecovery, error) {
	const q = `SELECT recovery_no, broker_ref, rate_pct, surveyor_ref, effective_date, port_of_loading
		FROM qnm.broker_recovery WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRecoveryByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerRecovery
	for rows.Next() {
		var r BrokerRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.BrokerRef, &r.RatePct, &r.SurveyorRef, &r.EffectiveDate, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

