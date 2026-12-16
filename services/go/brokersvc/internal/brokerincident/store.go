// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerIncidentByIncidentNo returns every broker incident matching the incident no.
func (s *Store) FindBrokerIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]BrokerIncident, error) {
	const q = `SELECT incident_no, broker_ref, created_ts, expiry_date, effective_date, currency_code
		FROM qnm.broker_incident WHERE incident_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerIncident
	for rows.Next() {
		var r BrokerIncident
		if err := rows.Scan(&r.IncidentNo, &r.BrokerRef, &r.CreatedTs, &r.ExpiryDate, &r.EffectiveDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerIncidentWithinAuthority3 reports on broker incident before it reaches the ledger.
func IsBrokerIncidentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsBrokerIncidentWithinTolerance2 recalculates broker incident before it reaches the ledger.
func IsBrokerIncidentWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindBrokerIncidentByEffectiveDate returns every broker incident matching the effective date.
func (s *Store) FindBrokerIncidentByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]BrokerIncident, error) {
	const q = `SELECT incident_no, broker_ref, created_ts, expiry_date, effective_date, currency_code
		FROM qnm.broker_incident WHERE effective_date = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerIncidentByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []BrokerIncident
	for rows.Next() {
		var r BrokerIncident
		if err := rows.Scan(&r.IncidentNo, &r.BrokerRef, &r.CreatedTs, &r.ExpiryDate, &r.EffectiveDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerIncidentWithinLimit3 loads broker incident when the surveyor report arrives.
func IsBrokerIncidentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsBrokerIncidentWithinAuthority4 allocates broker incident for the monthly bordereau.
func IsBrokerIncidentWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindBrokerIncidentBySettlementDate returns every broker incident matching the settlement date.
func (s *Store) FindBrokerIncidentBySettlementDate(ctx context.Context, settlementDate time.Time) ([]BrokerIncident, error) {
	const q = `SELECT incident_no, broker_ref, created_ts, expiry_date, effective_date, currency_code
		FROM qnm.broker_incident WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerIncidentBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []BrokerIncident
	for rows.Next() {
		var r BrokerIncident
		if err := rows.Scan(&r.IncidentNo, &r.BrokerRef, &r.CreatedTs, &r.ExpiryDate, &r.EffectiveDate, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

