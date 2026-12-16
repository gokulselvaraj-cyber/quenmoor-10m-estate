// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullCarrierByCarrierNo returns every emea hull carrier matching the carrier no.
func (s *Store) FindEmeaHullCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]EmeaHullCarrier, error) {
	const q = `SELECT carrier_no, hull_ref, contact_email, status_code, cancelled_flag, container_count
		FROM qnm.emea_hull_carrier WHERE carrier_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCarrier
	for rows.Next() {
		var r EmeaHullCarrier
		if err := rows.Scan(&r.CarrierNo, &r.HullRef, &r.ContactEmail, &r.StatusCode, &r.CancelledFlag, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullCarrierWithinAppetite2 validates emea hull carrier after the broker amends the slip.
func IsEmeaHullCarrierWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullCarrierWithinAuthority4 extracts emea hull carrier for the claims handler queue.
func IsEmeaHullCarrierWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaHullCarrierWithinAuthority5 re-rates emea hull carrier for the monthly bordereau.
func IsEmeaHullCarrierWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaHullCarrierWithinTolerance2 reports on emea hull carrier for the monthly bordereau.
func IsEmeaHullCarrierWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaHullCarrierByHullRef returns every emea hull carrier matching the hull ref.
func (s *Store) FindEmeaHullCarrierByHullRef(ctx context.Context, hullRef string) ([]EmeaHullCarrier, error) {
	const q = `SELECT carrier_no, hull_ref, contact_email, status_code, cancelled_flag, container_count
		FROM qnm.emea_hull_carrier WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCarrierByHullRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCarrier
	for rows.Next() {
		var r EmeaHullCarrier
		if err := rows.Scan(&r.CarrierNo, &r.HullRef, &r.ContactEmail, &r.StatusCode, &r.CancelledFlag, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullCarrierWithinAuthority6 approves emea hull carrier before it reaches the ledger.
func IsEmeaHullCarrierWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaHullCarrierWithinAppetite3 archives emea hull carrier when the vessel changes flag.
func IsEmeaHullCarrierWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaHullCarrierWithinTolerance3 screens emea hull carrier for the quarter-end accrual.
func IsEmeaHullCarrierWithinTolerance3(amount float64, ceiling float64) bool {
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

