// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerExclusionByExclusionNo returns every broker exclusion matching the exclusion no.
func (s *Store) FindBrokerExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]BrokerExclusion, error) {
	const q = `SELECT exclusion_no, broker_ref, contact_email, currency_code, updated_ts, peril_code
		FROM qnm.broker_exclusion WHERE exclusion_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerExclusion
	for rows.Next() {
		var r BrokerExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.BrokerRef, &r.ContactEmail, &r.CurrencyCode, &r.UpdatedTs, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerExclusionByBrokerRef returns every broker exclusion matching the broker ref.
func (s *Store) FindBrokerExclusionByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerExclusion, error) {
	const q = `SELECT exclusion_no, broker_ref, contact_email, currency_code, updated_ts, peril_code
		FROM qnm.broker_exclusion WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExclusionByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerExclusion
	for rows.Next() {
		var r BrokerExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.BrokerRef, &r.ContactEmail, &r.CurrencyCode, &r.UpdatedTs, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerExclusionWithinLimit approves broker exclusion for the monthly bordereau.
func IsBrokerExclusionWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerExclusionWithinTolerance2 re-rates broker exclusion so finance can reconcile.
func IsBrokerExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsBrokerExclusionWithinLimit2 extracts broker exclusion when the vessel changes flag.
func IsBrokerExclusionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerExclusionWithinTolerance3 recalculates broker exclusion for the claims handler queue.
func IsBrokerExclusionWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindBrokerExclusionByContactEmail returns every broker exclusion matching the contact email.
func (s *Store) FindBrokerExclusionByContactEmail(ctx context.Context, contactEmail string) ([]BrokerExclusion, error) {
	const q = `SELECT exclusion_no, broker_ref, contact_email, currency_code, updated_ts, peril_code
		FROM qnm.broker_exclusion WHERE contact_email = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExclusionByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []BrokerExclusion
	for rows.Next() {
		var r BrokerExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.BrokerRef, &r.ContactEmail, &r.CurrencyCode, &r.UpdatedTs, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerExclusionByExclusionNo2 returns every broker exclusion matching the exclusion no.
func (s *Store) FindBrokerExclusionByExclusionNo2(ctx context.Context, exclusionNo string) ([]BrokerExclusion, error) {
	const q = `SELECT exclusion_no, broker_ref, contact_email, currency_code, updated_ts, peril_code
		FROM qnm.broker_exclusion WHERE exclusion_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExclusionByExclusionNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerExclusion
	for rows.Next() {
		var r BrokerExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.BrokerRef, &r.ContactEmail, &r.CurrencyCode, &r.UpdatedTs, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

