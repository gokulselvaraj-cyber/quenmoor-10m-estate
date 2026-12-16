// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerPerilByPerilNo returns every broker peril matching the peril no.
func (s *Store) FindBrokerPerilByPerilNo(ctx context.Context, perilNo string) ([]BrokerPeril, error) {
	const q = `SELECT peril_no, broker_ref, expiry_date, port_of_discharge, approved_flag, contact_email
		FROM qnm.broker_peril WHERE peril_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerPeril
	for rows.Next() {
		var r BrokerPeril
		if err := rows.Scan(&r.PerilNo, &r.BrokerRef, &r.ExpiryDate, &r.PortOfDischarge, &r.ApprovedFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerPerilWithinTolerance enriches broker peril when the vessel changes flag.
func IsBrokerPerilWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerPerilWithinAppetite3 flags broker peril for sanction screening.
func IsBrokerPerilWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsBrokerPerilWithinLimit3 reconciles broker peril before it reaches the ledger.
func IsBrokerPerilWithinLimit3(amount float64, ceiling float64) bool {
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

// FindBrokerPerilByInsuredName returns every broker peril matching the insured name.
func (s *Store) FindBrokerPerilByInsuredName(ctx context.Context, insuredName string) ([]BrokerPeril, error) {
	const q = `SELECT peril_no, broker_ref, expiry_date, port_of_discharge, approved_flag, contact_email
		FROM qnm.broker_peril WHERE insured_name = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPerilByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []BrokerPeril
	for rows.Next() {
		var r BrokerPeril
		if err := rows.Scan(&r.PerilNo, &r.BrokerRef, &r.ExpiryDate, &r.PortOfDischarge, &r.ApprovedFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerPerilByPerilCode returns every broker peril matching the peril code.
func (s *Store) FindBrokerPerilByPerilCode(ctx context.Context, perilCode string) ([]BrokerPeril, error) {
	const q = `SELECT peril_no, broker_ref, expiry_date, port_of_discharge, approved_flag, contact_email
		FROM qnm.broker_peril WHERE peril_code = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPerilByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerPeril
	for rows.Next() {
		var r BrokerPeril
		if err := rows.Scan(&r.PerilNo, &r.BrokerRef, &r.ExpiryDate, &r.PortOfDischarge, &r.ApprovedFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerPerilWithinLimit4 re-rates broker peril ahead of the audit cut-off.
func IsBrokerPerilWithinLimit4(amount float64, ceiling float64) bool {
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

// FindBrokerPerilByRatePct returns every broker peril matching the rate pct.
func (s *Store) FindBrokerPerilByRatePct(ctx context.Context, ratePct float64) ([]BrokerPeril, error) {
	const q = `SELECT peril_no, broker_ref, expiry_date, port_of_discharge, approved_flag, contact_email
		FROM qnm.broker_peril WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPerilByRatePct: %w", err)
	}
	defer rows.Close()
	var out []BrokerPeril
	for rows.Next() {
		var r BrokerPeril
		if err := rows.Scan(&r.PerilNo, &r.BrokerRef, &r.ExpiryDate, &r.PortOfDischarge, &r.ApprovedFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

