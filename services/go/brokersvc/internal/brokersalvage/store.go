// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokersalvage

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads broker salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerSalvageBySalvageNo returns every broker salvage matching the salvage no.
func (s *Store) FindBrokerSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]BrokerSalvage, error) {
	const q = `SELECT salvage_no, broker_ref, peril_code, effective_date, line_count, country_code
		FROM qnm.broker_salvage WHERE salvage_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerSalvage
	for rows.Next() {
		var r BrokerSalvage
		if err := rows.Scan(&r.SalvageNo, &r.BrokerRef, &r.PerilCode, &r.EffectiveDate, &r.LineCount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerSalvageByEffectiveDate returns every broker salvage matching the effective date.
func (s *Store) FindBrokerSalvageByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]BrokerSalvage, error) {
	const q = `SELECT salvage_no, broker_ref, peril_code, effective_date, line_count, country_code
		FROM qnm.broker_salvage WHERE effective_date = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSalvageByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []BrokerSalvage
	for rows.Next() {
		var r BrokerSalvage
		if err := rows.Scan(&r.SalvageNo, &r.BrokerRef, &r.PerilCode, &r.EffectiveDate, &r.LineCount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerSalvageByGrossWeightKg returns every broker salvage matching the gross weight kg.
func (s *Store) FindBrokerSalvageByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]BrokerSalvage, error) {
	const q = `SELECT salvage_no, broker_ref, peril_code, effective_date, line_count, country_code
		FROM qnm.broker_salvage WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSalvageByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []BrokerSalvage
	for rows.Next() {
		var r BrokerSalvage
		if err := rows.Scan(&r.SalvageNo, &r.BrokerRef, &r.PerilCode, &r.EffectiveDate, &r.LineCount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

