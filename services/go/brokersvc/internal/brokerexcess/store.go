// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerExcessByExcessNo returns every broker excess matching the excess no.
func (s *Store) FindBrokerExcessByExcessNo(ctx context.Context, excessNo string) ([]BrokerExcess, error) {
	const q = `SELECT excess_no, broker_ref, deductible_amount, created_ts, net_amount, contact_email
		FROM qnm.broker_excess WHERE excess_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerExcess
	for rows.Next() {
		var r BrokerExcess
		if err := rows.Scan(&r.ExcessNo, &r.BrokerRef, &r.DeductibleAmount, &r.CreatedTs, &r.NetAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerExcessWithinTolerance validates broker excess for the nightly close.
func IsBrokerExcessWithinTolerance(amount float64, ceiling float64) bool {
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

// FindBrokerExcessByPortOfDischarge returns every broker excess matching the port of discharge.
func (s *Store) FindBrokerExcessByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]BrokerExcess, error) {
	const q = `SELECT excess_no, broker_ref, deductible_amount, created_ts, net_amount, contact_email
		FROM qnm.broker_excess WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExcessByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []BrokerExcess
	for rows.Next() {
		var r BrokerExcess
		if err := rows.Scan(&r.ExcessNo, &r.BrokerRef, &r.DeductibleAmount, &r.CreatedTs, &r.NetAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerExcessWithinAppetite3 posts broker excess after the broker amends the slip.
func IsBrokerExcessWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindBrokerExcessByCreatedTs returns every broker excess matching the created ts.
func (s *Store) FindBrokerExcessByCreatedTs(ctx context.Context, createdTs time.Time) ([]BrokerExcess, error) {
	const q = `SELECT excess_no, broker_ref, deductible_amount, created_ts, net_amount, contact_email
		FROM qnm.broker_excess WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExcessByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []BrokerExcess
	for rows.Next() {
		var r BrokerExcess
		if err := rows.Scan(&r.ExcessNo, &r.BrokerRef, &r.DeductibleAmount, &r.CreatedTs, &r.NetAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerExcessByLienFlag returns every broker excess matching the lien flag.
func (s *Store) FindBrokerExcessByLienFlag(ctx context.Context, lienFlag bool) ([]BrokerExcess, error) {
	const q = `SELECT excess_no, broker_ref, deductible_amount, created_ts, net_amount, contact_email
		FROM qnm.broker_excess WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExcessByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []BrokerExcess
	for rows.Next() {
		var r BrokerExcess
		if err := rows.Scan(&r.ExcessNo, &r.BrokerRef, &r.DeductibleAmount, &r.CreatedTs, &r.NetAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerExcessBySumInsured returns every broker excess matching the sum insured.
func (s *Store) FindBrokerExcessBySumInsured(ctx context.Context, sumInsured float64) ([]BrokerExcess, error) {
	const q = `SELECT excess_no, broker_ref, deductible_amount, created_ts, net_amount, contact_email
		FROM qnm.broker_excess WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExcessBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []BrokerExcess
	for rows.Next() {
		var r BrokerExcess
		if err := rows.Scan(&r.ExcessNo, &r.BrokerRef, &r.DeductibleAmount, &r.CreatedTs, &r.NetAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerExcessWithinAuthority2 recalculates broker excess for sanction screening.
func IsBrokerExcessWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsBrokerExcessWithinAuthority3 posts broker excess after the broker amends the slip.
func IsBrokerExcessWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindBrokerExcessByVesselName returns every broker excess matching the vessel name.
func (s *Store) FindBrokerExcessByVesselName(ctx context.Context, vesselName string) ([]BrokerExcess, error) {
	const q = `SELECT excess_no, broker_ref, deductible_amount, created_ts, net_amount, contact_email
		FROM qnm.broker_excess WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerExcessByVesselName: %w", err)
	}
	defer rows.Close()
	var out []BrokerExcess
	for rows.Next() {
		var r BrokerExcess
		if err := rows.Scan(&r.ExcessNo, &r.BrokerRef, &r.DeductibleAmount, &r.CreatedTs, &r.NetAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

