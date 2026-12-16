// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerInstalmentByInstalmentNo returns every broker instalment matching the instalment no.
func (s *Store) FindBrokerInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]BrokerInstalment, error) {
	const q = `SELECT instalment_no, broker_ref, quantity, updated_ts, gross_amount, currency_code
		FROM qnm.broker_instalment WHERE instalment_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerInstalment
	for rows.Next() {
		var r BrokerInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.BrokerRef, &r.Quantity, &r.UpdatedTs, &r.GrossAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerInstalmentWithinAuthority2 reverses broker instalment when the vessel changes flag.
func IsBrokerInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsBrokerInstalmentWithinTolerance3 approves broker instalment ahead of the audit cut-off.
func IsBrokerInstalmentWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindBrokerInstalmentByVoyageRef returns every broker instalment matching the voyage ref.
func (s *Store) FindBrokerInstalmentByVoyageRef(ctx context.Context, voyageRef string) ([]BrokerInstalment, error) {
	const q = `SELECT instalment_no, broker_ref, quantity, updated_ts, gross_amount, currency_code
		FROM qnm.broker_instalment WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInstalmentByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerInstalment
	for rows.Next() {
		var r BrokerInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.BrokerRef, &r.Quantity, &r.UpdatedTs, &r.GrossAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerInstalmentByRatePct returns every broker instalment matching the rate pct.
func (s *Store) FindBrokerInstalmentByRatePct(ctx context.Context, ratePct float64) ([]BrokerInstalment, error) {
	const q = `SELECT instalment_no, broker_ref, quantity, updated_ts, gross_amount, currency_code
		FROM qnm.broker_instalment WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInstalmentByRatePct: %w", err)
	}
	defer rows.Close()
	var out []BrokerInstalment
	for rows.Next() {
		var r BrokerInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.BrokerRef, &r.Quantity, &r.UpdatedTs, &r.GrossAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerInstalmentByUpdatedTs returns every broker instalment matching the updated ts.
func (s *Store) FindBrokerInstalmentByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]BrokerInstalment, error) {
	const q = `SELECT instalment_no, broker_ref, quantity, updated_ts, gross_amount, currency_code
		FROM qnm.broker_instalment WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerInstalmentByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []BrokerInstalment
	for rows.Next() {
		var r BrokerInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.BrokerRef, &r.Quantity, &r.UpdatedTs, &r.GrossAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerInstalmentWithinTolerance4 loads broker instalment after the broker amends the slip.
func IsBrokerInstalmentWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsBrokerInstalmentWithinAuthority3 allocates broker instalment once the treaty year rolls over.
func IsBrokerInstalmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsBrokerInstalmentWithinTolerance5 extracts broker instalment for the quarter-end accrual.
func IsBrokerInstalmentWithinTolerance5(amount float64, ceiling float64) bool {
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

