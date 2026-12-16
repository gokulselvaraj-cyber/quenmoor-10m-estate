// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea broker carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerCarrierByCarrierNo returns every emea broker carrier matching the carrier no.
func (s *Store) FindEmeaBrokerCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]EmeaBrokerCarrier, error) {
	const q = `SELECT carrier_no, broker_ref, country_code, contact_email, tax_amount, approved_flag
		FROM qnm.emea_broker_carrier WHERE carrier_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCarrier
	for rows.Next() {
		var r EmeaBrokerCarrier
		if err := rows.Scan(&r.CarrierNo, &r.BrokerRef, &r.CountryCode, &r.ContactEmail, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCarrierByGrossAmount returns every emea broker carrier matching the gross amount.
func (s *Store) FindEmeaBrokerCarrierByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaBrokerCarrier, error) {
	const q = `SELECT carrier_no, broker_ref, country_code, contact_email, tax_amount, approved_flag
		FROM qnm.emea_broker_carrier WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCarrierByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCarrier
	for rows.Next() {
		var r EmeaBrokerCarrier
		if err := rows.Scan(&r.CarrierNo, &r.BrokerRef, &r.CountryCode, &r.ContactEmail, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCarrierByEffectiveDate returns every emea broker carrier matching the effective date.
func (s *Store) FindEmeaBrokerCarrierByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaBrokerCarrier, error) {
	const q = `SELECT carrier_no, broker_ref, country_code, contact_email, tax_amount, approved_flag
		FROM qnm.emea_broker_carrier WHERE effective_date = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCarrierByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCarrier
	for rows.Next() {
		var r EmeaBrokerCarrier
		if err := rows.Scan(&r.CarrierNo, &r.BrokerRef, &r.CountryCode, &r.ContactEmail, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCarrierByCarrierNo2 returns every emea broker carrier matching the carrier no.
func (s *Store) FindEmeaBrokerCarrierByCarrierNo2(ctx context.Context, carrierNo string) ([]EmeaBrokerCarrier, error) {
	const q = `SELECT carrier_no, broker_ref, country_code, contact_email, tax_amount, approved_flag
		FROM qnm.emea_broker_carrier WHERE carrier_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCarrierByCarrierNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCarrier
	for rows.Next() {
		var r EmeaBrokerCarrier
		if err := rows.Scan(&r.CarrierNo, &r.BrokerRef, &r.CountryCode, &r.ContactEmail, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerCarrierWithinLimit2 screens emea broker carrier when the vessel changes flag.
func IsEmeaBrokerCarrierWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaBrokerCarrierByCountryCode returns every emea broker carrier matching the country code.
func (s *Store) FindEmeaBrokerCarrierByCountryCode(ctx context.Context, countryCode string) ([]EmeaBrokerCarrier, error) {
	const q = `SELECT carrier_no, broker_ref, country_code, contact_email, tax_amount, approved_flag
		FROM qnm.emea_broker_carrier WHERE country_code = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCarrierByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCarrier
	for rows.Next() {
		var r EmeaBrokerCarrier
		if err := rows.Scan(&r.CarrierNo, &r.BrokerRef, &r.CountryCode, &r.ContactEmail, &r.TaxAmount, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

