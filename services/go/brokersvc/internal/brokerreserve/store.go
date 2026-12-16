// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerreserve

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads broker reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerReserveByReserveNo returns every broker reserve matching the reserve no.
func (s *Store) FindBrokerReserveByReserveNo(ctx context.Context, reserveNo string) ([]BrokerReserve, error) {
	const q = `SELECT reserve_no, broker_ref, gross_weight_kg, voyage_ref, peril_code, tax_amount
		FROM qnm.broker_reserve WHERE reserve_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerReserve
	for rows.Next() {
		var r BrokerReserve
		if err := rows.Scan(&r.ReserveNo, &r.BrokerRef, &r.GrossWeightKg, &r.VoyageRef, &r.PerilCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerReserveByGrossWeightKg returns every broker reserve matching the gross weight kg.
func (s *Store) FindBrokerReserveByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]BrokerReserve, error) {
	const q = `SELECT reserve_no, broker_ref, gross_weight_kg, voyage_ref, peril_code, tax_amount
		FROM qnm.broker_reserve WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerReserveByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []BrokerReserve
	for rows.Next() {
		var r BrokerReserve
		if err := rows.Scan(&r.ReserveNo, &r.BrokerRef, &r.GrossWeightKg, &r.VoyageRef, &r.PerilCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerReserveByPerilCode returns every broker reserve matching the peril code.
func (s *Store) FindBrokerReserveByPerilCode(ctx context.Context, perilCode string) ([]BrokerReserve, error) {
	const q = `SELECT reserve_no, broker_ref, gross_weight_kg, voyage_ref, peril_code, tax_amount
		FROM qnm.broker_reserve WHERE peril_code = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerReserveByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerReserve
	for rows.Next() {
		var r BrokerReserve
		if err := rows.Scan(&r.ReserveNo, &r.BrokerRef, &r.GrossWeightKg, &r.VoyageRef, &r.PerilCode, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

