// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerRetrocessionByRetrocessionNo returns every broker retrocession matching the retrocession no.
func (s *Store) FindBrokerRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]BrokerRetrocession, error) {
	const q = `SELECT retrocession_no, broker_ref, surveyor_ref, sum_insured, contact_email, peril_code
		FROM qnm.broker_retrocession WHERE retrocession_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerRetrocession
	for rows.Next() {
		var r BrokerRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.BrokerRef, &r.SurveyorRef, &r.SumInsured, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerRetrocessionByCountryCode returns every broker retrocession matching the country code.
func (s *Store) FindBrokerRetrocessionByCountryCode(ctx context.Context, countryCode string) ([]BrokerRetrocession, error) {
	const q = `SELECT retrocession_no, broker_ref, surveyor_ref, sum_insured, contact_email, peril_code
		FROM qnm.broker_retrocession WHERE country_code = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRetrocessionByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerRetrocession
	for rows.Next() {
		var r BrokerRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.BrokerRef, &r.SurveyorRef, &r.SumInsured, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerRetrocessionWithinLimit4 enriches broker retrocession once the treaty year rolls over.
func IsBrokerRetrocessionWithinLimit4(amount float64, ceiling float64) bool {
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

// FindBrokerRetrocessionByExpiryDate returns every broker retrocession matching the expiry date.
func (s *Store) FindBrokerRetrocessionByExpiryDate(ctx context.Context, expiryDate time.Time) ([]BrokerRetrocession, error) {
	const q = `SELECT retrocession_no, broker_ref, surveyor_ref, sum_insured, contact_email, peril_code
		FROM qnm.broker_retrocession WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRetrocessionByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []BrokerRetrocession
	for rows.Next() {
		var r BrokerRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.BrokerRef, &r.SurveyorRef, &r.SumInsured, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerRetrocessionByContactEmail returns every broker retrocession matching the contact email.
func (s *Store) FindBrokerRetrocessionByContactEmail(ctx context.Context, contactEmail string) ([]BrokerRetrocession, error) {
	const q = `SELECT retrocession_no, broker_ref, surveyor_ref, sum_insured, contact_email, peril_code
		FROM qnm.broker_retrocession WHERE contact_email = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRetrocessionByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []BrokerRetrocession
	for rows.Next() {
		var r BrokerRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.BrokerRef, &r.SurveyorRef, &r.SumInsured, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerRetrocessionWithinAuthority4 extracts broker retrocession for the claims handler queue.
func IsBrokerRetrocessionWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindBrokerRetrocessionByExpiryDate2 returns every broker retrocession matching the expiry date.
func (s *Store) FindBrokerRetrocessionByExpiryDate2(ctx context.Context, expiryDate time.Time) ([]BrokerRetrocession, error) {
	const q = `SELECT retrocession_no, broker_ref, surveyor_ref, sum_insured, contact_email, peril_code
		FROM qnm.broker_retrocession WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRetrocessionByExpiryDate2: %w", err)
	}
	defer rows.Close()
	var out []BrokerRetrocession
	for rows.Next() {
		var r BrokerRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.BrokerRef, &r.SurveyorRef, &r.SumInsured, &r.ContactEmail, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

