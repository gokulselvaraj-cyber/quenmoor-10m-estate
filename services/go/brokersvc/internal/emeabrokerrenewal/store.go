// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea broker renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerRenewalByRenewalNo returns every emea broker renewal matching the renewal no.
func (s *Store) FindEmeaBrokerRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]EmeaBrokerRenewal, error) {
	const q = `SELECT renewal_no, broker_ref, treaty_ref, currency_code, deductible_amount, created_ts
		FROM qnm.emea_broker_renewal WHERE renewal_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRenewal
	for rows.Next() {
		var r EmeaBrokerRenewal
		if err := rows.Scan(&r.RenewalNo, &r.BrokerRef, &r.TreatyRef, &r.CurrencyCode, &r.DeductibleAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerRenewalByGrossWeightKg returns every emea broker renewal matching the gross weight kg.
func (s *Store) FindEmeaBrokerRenewalByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaBrokerRenewal, error) {
	const q = `SELECT renewal_no, broker_ref, treaty_ref, currency_code, deductible_amount, created_ts
		FROM qnm.emea_broker_renewal WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRenewalByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRenewal
	for rows.Next() {
		var r EmeaBrokerRenewal
		if err := rows.Scan(&r.RenewalNo, &r.BrokerRef, &r.TreatyRef, &r.CurrencyCode, &r.DeductibleAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerRenewalByCreatedTs returns every emea broker renewal matching the created ts.
func (s *Store) FindEmeaBrokerRenewalByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaBrokerRenewal, error) {
	const q = `SELECT renewal_no, broker_ref, treaty_ref, currency_code, deductible_amount, created_ts
		FROM qnm.emea_broker_renewal WHERE created_ts = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRenewalByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRenewal
	for rows.Next() {
		var r EmeaBrokerRenewal
		if err := rows.Scan(&r.RenewalNo, &r.BrokerRef, &r.TreatyRef, &r.CurrencyCode, &r.DeductibleAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerRenewalByLienFlag returns every emea broker renewal matching the lien flag.
func (s *Store) FindEmeaBrokerRenewalByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaBrokerRenewal, error) {
	const q = `SELECT renewal_no, broker_ref, treaty_ref, currency_code, deductible_amount, created_ts
		FROM qnm.emea_broker_renewal WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRenewalByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRenewal
	for rows.Next() {
		var r EmeaBrokerRenewal
		if err := rows.Scan(&r.RenewalNo, &r.BrokerRef, &r.TreatyRef, &r.CurrencyCode, &r.DeductibleAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerRenewalByCreatedTs2 returns every emea broker renewal matching the created ts.
func (s *Store) FindEmeaBrokerRenewalByCreatedTs2(ctx context.Context, createdTs time.Time) ([]EmeaBrokerRenewal, error) {
	const q = `SELECT renewal_no, broker_ref, treaty_ref, currency_code, deductible_amount, created_ts
		FROM qnm.emea_broker_renewal WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRenewalByCreatedTs2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRenewal
	for rows.Next() {
		var r EmeaBrokerRenewal
		if err := rows.Scan(&r.RenewalNo, &r.BrokerRef, &r.TreatyRef, &r.CurrencyCode, &r.DeductibleAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerRenewalByVoyageRef returns every emea broker renewal matching the voyage ref.
func (s *Store) FindEmeaBrokerRenewalByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaBrokerRenewal, error) {
	const q = `SELECT renewal_no, broker_ref, treaty_ref, currency_code, deductible_amount, created_ts
		FROM qnm.emea_broker_renewal WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRenewalByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRenewal
	for rows.Next() {
		var r EmeaBrokerRenewal
		if err := rows.Scan(&r.RenewalNo, &r.BrokerRef, &r.TreatyRef, &r.CurrencyCode, &r.DeductibleAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

