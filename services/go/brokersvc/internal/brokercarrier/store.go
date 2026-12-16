// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerCarrierByCarrierNo returns every broker carrier matching the carrier no.
func (s *Store) FindBrokerCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]BrokerCarrier, error) {
	const q = `SELECT carrier_no, broker_ref, contact_email, effective_date, deductible_amount, port_of_loading
		FROM qnm.broker_carrier WHERE carrier_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerCarrier
	for rows.Next() {
		var r BrokerCarrier
		if err := rows.Scan(&r.CarrierNo, &r.BrokerRef, &r.ContactEmail, &r.EffectiveDate, &r.DeductibleAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerCarrierWithinAuthority2 re-rates broker carrier for the monthly bordereau.
func IsBrokerCarrierWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsBrokerCarrierWithinAppetite2 recalculates broker carrier for the monthly bordereau.
func IsBrokerCarrierWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindBrokerCarrierByCarrierNo2 returns every broker carrier matching the carrier no.
func (s *Store) FindBrokerCarrierByCarrierNo2(ctx context.Context, carrierNo string) ([]BrokerCarrier, error) {
	const q = `SELECT carrier_no, broker_ref, contact_email, effective_date, deductible_amount, port_of_loading
		FROM qnm.broker_carrier WHERE carrier_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCarrierByCarrierNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerCarrier
	for rows.Next() {
		var r BrokerCarrier
		if err := rows.Scan(&r.CarrierNo, &r.BrokerRef, &r.ContactEmail, &r.EffectiveDate, &r.DeductibleAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerCarrierWithinAppetite3 loads broker carrier before it reaches the ledger.
func IsBrokerCarrierWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsBrokerCarrierWithinAuthority3 reports on broker carrier for the monthly bordereau.
func IsBrokerCarrierWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsBrokerCarrierWithinTolerance flags broker carrier so finance can reconcile.
func IsBrokerCarrierWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindBrokerCarrierByCreatedTs returns every broker carrier matching the created ts.
func (s *Store) FindBrokerCarrierByCreatedTs(ctx context.Context, createdTs time.Time) ([]BrokerCarrier, error) {
	const q = `SELECT carrier_no, broker_ref, contact_email, effective_date, deductible_amount, port_of_loading
		FROM qnm.broker_carrier WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerCarrierByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []BrokerCarrier
	for rows.Next() {
		var r BrokerCarrier
		if err := rows.Scan(&r.CarrierNo, &r.BrokerRef, &r.ContactEmail, &r.EffectiveDate, &r.DeductibleAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerCarrierWithinAuthority4 re-rates broker carrier for the monthly bordereau.
func IsBrokerCarrierWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsBrokerCarrierWithinLimit2 recalculates broker carrier before it reaches the ledger.
func IsBrokerCarrierWithinLimit2(amount float64, ceiling float64) bool {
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

