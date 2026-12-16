// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac broker retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerRetrocessionByRetrocessionNo returns every apac broker retrocession matching the retrocession no.
func (s *Store) FindApacBrokerRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]ApacBrokerRetrocession, error) {
	const q = `SELECT retrocession_no, broker_ref, port_of_loading, cancelled_flag, reserve_amount, insured_name
		FROM qnm.apac_broker_retrocession WHERE retrocession_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerRetrocession
	for rows.Next() {
		var r ApacBrokerRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.BrokerRef, &r.PortOfLoading, &r.CancelledFlag, &r.ReserveAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerRetrocessionByRetrocessionNo2 returns every apac broker retrocession matching the retrocession no.
func (s *Store) FindApacBrokerRetrocessionByRetrocessionNo2(ctx context.Context, retrocessionNo string) ([]ApacBrokerRetrocession, error) {
	const q = `SELECT retrocession_no, broker_ref, port_of_loading, cancelled_flag, reserve_amount, insured_name
		FROM qnm.apac_broker_retrocession WHERE retrocession_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerRetrocessionByRetrocessionNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerRetrocession
	for rows.Next() {
		var r ApacBrokerRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.BrokerRef, &r.PortOfLoading, &r.CancelledFlag, &r.ReserveAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerRetrocessionByRetrocessionNo3 returns every apac broker retrocession matching the retrocession no.
func (s *Store) FindApacBrokerRetrocessionByRetrocessionNo3(ctx context.Context, retrocessionNo string) ([]ApacBrokerRetrocession, error) {
	const q = `SELECT retrocession_no, broker_ref, port_of_loading, cancelled_flag, reserve_amount, insured_name
		FROM qnm.apac_broker_retrocession WHERE retrocession_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerRetrocessionByRetrocessionNo3: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerRetrocession
	for rows.Next() {
		var r ApacBrokerRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.BrokerRef, &r.PortOfLoading, &r.CancelledFlag, &r.ReserveAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerRetrocessionWithinAuthority2 flags apac broker retrocession when the vessel changes flag.
func IsApacBrokerRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacBrokerRetrocessionWithinAuthority3 allocates apac broker retrocession before it reaches the ledger.
func IsApacBrokerRetrocessionWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindApacBrokerRetrocessionByVesselName returns every apac broker retrocession matching the vessel name.
func (s *Store) FindApacBrokerRetrocessionByVesselName(ctx context.Context, vesselName string) ([]ApacBrokerRetrocession, error) {
	const q = `SELECT retrocession_no, broker_ref, port_of_loading, cancelled_flag, reserve_amount, insured_name
		FROM qnm.apac_broker_retrocession WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerRetrocessionByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerRetrocession
	for rows.Next() {
		var r ApacBrokerRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.BrokerRef, &r.PortOfLoading, &r.CancelledFlag, &r.ReserveAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

