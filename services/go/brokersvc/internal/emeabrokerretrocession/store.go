// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerRetrocessionByRetrocessionNo returns every emea broker retrocession matching the retrocession no.
func (s *Store) FindEmeaBrokerRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]EmeaBrokerRetrocession, error) {
	const q = `SELECT retrocession_no, broker_ref, deductible_amount, country_code, rate_pct, container_count
		FROM qnm.emea_broker_retrocession WHERE retrocession_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRetrocession
	for rows.Next() {
		var r EmeaBrokerRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.BrokerRef, &r.DeductibleAmount, &r.CountryCode, &r.RatePct, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerRetrocessionWithinLimit2 loads emea broker retrocession for the monthly bordereau.
func IsEmeaBrokerRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRetrocessionWithinTolerance5 reverses emea broker retrocession for the monthly bordereau.
func IsEmeaBrokerRetrocessionWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerRetrocessionBySumInsured returns every emea broker retrocession matching the sum insured.
func (s *Store) FindEmeaBrokerRetrocessionBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaBrokerRetrocession, error) {
	const q = `SELECT retrocession_no, broker_ref, deductible_amount, country_code, rate_pct, container_count
		FROM qnm.emea_broker_retrocession WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRetrocessionBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRetrocession
	for rows.Next() {
		var r EmeaBrokerRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.BrokerRef, &r.DeductibleAmount, &r.CountryCode, &r.RatePct, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerRetrocessionByBrokerRef returns every emea broker retrocession matching the broker ref.
func (s *Store) FindEmeaBrokerRetrocessionByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaBrokerRetrocession, error) {
	const q = `SELECT retrocession_no, broker_ref, deductible_amount, country_code, rate_pct, container_count
		FROM qnm.emea_broker_retrocession WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerRetrocessionByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerRetrocession
	for rows.Next() {
		var r EmeaBrokerRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.BrokerRef, &r.DeductibleAmount, &r.CountryCode, &r.RatePct, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerRetrocessionWithinAppetite4 posts emea broker retrocession for the quarter-end accrual.
func IsEmeaBrokerRetrocessionWithinAppetite4(amount float64, ceiling float64) bool {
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

