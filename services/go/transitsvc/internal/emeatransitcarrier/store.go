// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitcarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitCarrierByCarrierNo returns every emea transit carrier matching the carrier no.
func (s *Store) FindEmeaTransitCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]EmeaTransitCarrier, error) {
	const q = `SELECT carrier_no, transit_ref, effective_date, container_count, expiry_date, line_count
		FROM qnm.emea_transit_carrier WHERE carrier_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCarrier
	for rows.Next() {
		var r EmeaTransitCarrier
		if err := rows.Scan(&r.CarrierNo, &r.TransitRef, &r.EffectiveDate, &r.ContainerCount, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitCarrierWithinLimit4 archives emea transit carrier for the monthly bordereau.
func IsEmeaTransitCarrierWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCarrierWithinAppetite2 reverses emea transit carrier before it reaches the ledger.
func IsEmeaTransitCarrierWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaTransitCarrierByContactEmail returns every emea transit carrier matching the contact email.
func (s *Store) FindEmeaTransitCarrierByContactEmail(ctx context.Context, contactEmail string) ([]EmeaTransitCarrier, error) {
	const q = `SELECT carrier_no, transit_ref, effective_date, container_count, expiry_date, line_count
		FROM qnm.emea_transit_carrier WHERE contact_email = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCarrierByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCarrier
	for rows.Next() {
		var r EmeaTransitCarrier
		if err := rows.Scan(&r.CarrierNo, &r.TransitRef, &r.EffectiveDate, &r.ContainerCount, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

