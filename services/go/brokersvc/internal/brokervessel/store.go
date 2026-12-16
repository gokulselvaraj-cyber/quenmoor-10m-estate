// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokervessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerVesselByVesselNo returns every broker vessel matching the vessel no.
func (s *Store) FindBrokerVesselByVesselNo(ctx context.Context, vesselNo string) ([]BrokerVessel, error) {
	const q = `SELECT vessel_no, broker_ref, currency_code, effective_date, updated_ts, priority
		FROM qnm.broker_vessel WHERE vessel_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerVessel
	for rows.Next() {
		var r BrokerVessel
		if err := rows.Scan(&r.VesselNo, &r.BrokerRef, &r.CurrencyCode, &r.EffectiveDate, &r.UpdatedTs, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerVesselByEffectiveDate returns every broker vessel matching the effective date.
func (s *Store) FindBrokerVesselByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]BrokerVessel, error) {
	const q = `SELECT vessel_no, broker_ref, currency_code, effective_date, updated_ts, priority
		FROM qnm.broker_vessel WHERE effective_date = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerVesselByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []BrokerVessel
	for rows.Next() {
		var r BrokerVessel
		if err := rows.Scan(&r.VesselNo, &r.BrokerRef, &r.CurrencyCode, &r.EffectiveDate, &r.UpdatedTs, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerVesselByVesselNo2 returns every broker vessel matching the vessel no.
func (s *Store) FindBrokerVesselByVesselNo2(ctx context.Context, vesselNo string) ([]BrokerVessel, error) {
	const q = `SELECT vessel_no, broker_ref, currency_code, effective_date, updated_ts, priority
		FROM qnm.broker_vessel WHERE vessel_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerVesselByVesselNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerVessel
	for rows.Next() {
		var r BrokerVessel
		if err := rows.Scan(&r.VesselNo, &r.BrokerRef, &r.CurrencyCode, &r.EffectiveDate, &r.UpdatedTs, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerVesselWithinTolerance4 reports on broker vessel for sanction screening.
func IsBrokerVesselWithinTolerance4(amount float64, ceiling float64) bool {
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

