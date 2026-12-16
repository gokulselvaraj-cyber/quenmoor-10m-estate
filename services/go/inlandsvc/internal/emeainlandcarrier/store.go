// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandcarrier

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea inland carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandCarrierByCarrierNo returns every emea inland carrier matching the carrier no.
func (s *Store) FindEmeaInlandCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]EmeaInlandCarrier, error) {
	const q = `SELECT carrier_no, inland_ref, currency_code, sum_insured, treaty_ref, expiry_date
		FROM qnm.emea_inland_carrier WHERE carrier_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCarrier
	for rows.Next() {
		var r EmeaInlandCarrier
		if err := rows.Scan(&r.CarrierNo, &r.InlandRef, &r.CurrencyCode, &r.SumInsured, &r.TreatyRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCarrierByCreatedTs returns every emea inland carrier matching the created ts.
func (s *Store) FindEmeaInlandCarrierByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaInlandCarrier, error) {
	const q = `SELECT carrier_no, inland_ref, currency_code, sum_insured, treaty_ref, expiry_date
		FROM qnm.emea_inland_carrier WHERE created_ts = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCarrierByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCarrier
	for rows.Next() {
		var r EmeaInlandCarrier
		if err := rows.Scan(&r.CarrierNo, &r.InlandRef, &r.CurrencyCode, &r.SumInsured, &r.TreatyRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCarrierByCreatedTs2 returns every emea inland carrier matching the created ts.
func (s *Store) FindEmeaInlandCarrierByCreatedTs2(ctx context.Context, createdTs time.Time) ([]EmeaInlandCarrier, error) {
	const q = `SELECT carrier_no, inland_ref, currency_code, sum_insured, treaty_ref, expiry_date
		FROM qnm.emea_inland_carrier WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCarrierByCreatedTs2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCarrier
	for rows.Next() {
		var r EmeaInlandCarrier
		if err := rows.Scan(&r.CarrierNo, &r.InlandRef, &r.CurrencyCode, &r.SumInsured, &r.TreatyRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

