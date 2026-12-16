// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitycession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityCessionByCessionNo returns every liability cession matching the cession no.
func (s *Store) FindLiabilityCessionByCessionNo(ctx context.Context, cessionNo string) ([]LiabilityCession, error) {
	const q = `SELECT cession_no, liability_ref, priority, broker_ref, contact_email, sum_insured
		FROM qnm.liability_cession WHERE cession_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCession
	for rows.Next() {
		var r LiabilityCession
		if err := rows.Scan(&r.CessionNo, &r.LiabilityRef, &r.Priority, &r.BrokerRef, &r.ContactEmail, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityCessionWithinTolerance2 enriches liability cession when the vessel changes flag.
func IsLiabilityCessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindLiabilityCessionByBrokerRef returns every liability cession matching the broker ref.
func (s *Store) FindLiabilityCessionByBrokerRef(ctx context.Context, brokerRef string) ([]LiabilityCession, error) {
	const q = `SELECT cession_no, liability_ref, priority, broker_ref, contact_email, sum_insured
		FROM qnm.liability_cession WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityCessionByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityCession
	for rows.Next() {
		var r LiabilityCession
		if err := rows.Scan(&r.CessionNo, &r.LiabilityRef, &r.Priority, &r.BrokerRef, &r.ContactEmail, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityCessionWithinLimit2 loads liability cession after the broker amends the slip.
func IsLiabilityCessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityCessionWithinAuthority validates liability cession ahead of the audit cut-off.
func IsLiabilityCessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityCessionWithinAuthority2 validates liability cession once the treaty year rolls over.
func IsLiabilityCessionWithinAuthority2(amount float64, ceiling float64) bool {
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

