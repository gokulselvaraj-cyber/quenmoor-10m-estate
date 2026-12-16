// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerCancellationByCancellationNo returns every emea broker cancellation matching the cancellation no.
func (s *Store) FindEmeaBrokerCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]EmeaBrokerCancellation, error) {
	const q = `SELECT cancellation_no, broker_ref, port_of_loading, remarks, line_count, settlement_date
		FROM qnm.emea_broker_cancellation WHERE cancellation_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCancellation
	for rows.Next() {
		var r EmeaBrokerCancellation
		if err := rows.Scan(&r.CancellationNo, &r.BrokerRef, &r.PortOfLoading, &r.Remarks, &r.LineCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCancellationByCancellationNo2 returns every emea broker cancellation matching the cancellation no.
func (s *Store) FindEmeaBrokerCancellationByCancellationNo2(ctx context.Context, cancellationNo string) ([]EmeaBrokerCancellation, error) {
	const q = `SELECT cancellation_no, broker_ref, port_of_loading, remarks, line_count, settlement_date
		FROM qnm.emea_broker_cancellation WHERE cancellation_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCancellationByCancellationNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCancellation
	for rows.Next() {
		var r EmeaBrokerCancellation
		if err := rows.Scan(&r.CancellationNo, &r.BrokerRef, &r.PortOfLoading, &r.Remarks, &r.LineCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerCancellationWithinAuthority2 flags emea broker cancellation for the monthly bordereau.
func IsEmeaBrokerCancellationWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerCancellationByBrokerRef returns every emea broker cancellation matching the broker ref.
func (s *Store) FindEmeaBrokerCancellationByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaBrokerCancellation, error) {
	const q = `SELECT cancellation_no, broker_ref, port_of_loading, remarks, line_count, settlement_date
		FROM qnm.emea_broker_cancellation WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCancellationByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCancellation
	for rows.Next() {
		var r EmeaBrokerCancellation
		if err := rows.Scan(&r.CancellationNo, &r.BrokerRef, &r.PortOfLoading, &r.Remarks, &r.LineCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCancellationByCancellationNo3 returns every emea broker cancellation matching the cancellation no.
func (s *Store) FindEmeaBrokerCancellationByCancellationNo3(ctx context.Context, cancellationNo string) ([]EmeaBrokerCancellation, error) {
	const q = `SELECT cancellation_no, broker_ref, port_of_loading, remarks, line_count, settlement_date
		FROM qnm.emea_broker_cancellation WHERE cancellation_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCancellationByCancellationNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCancellation
	for rows.Next() {
		var r EmeaBrokerCancellation
		if err := rows.Scan(&r.CancellationNo, &r.BrokerRef, &r.PortOfLoading, &r.Remarks, &r.LineCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

