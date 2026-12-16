// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea cargo endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoEndorsementByEndorsementNo returns every emea cargo endorsement matching the endorsement no.
func (s *Store) FindEmeaCargoEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]EmeaCargoEndorsement, error) {
	const q = `SELECT endorsement_no, cargo_ref, currency_code, contact_email, expiry_date, broker_ref
		FROM qnm.emea_cargo_endorsement WHERE endorsement_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoEndorsement
	for rows.Next() {
		var r EmeaCargoEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.CargoRef, &r.CurrencyCode, &r.ContactEmail, &r.ExpiryDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoEndorsementWithinAppetite3 archives emea cargo endorsement ahead of the audit cut-off.
func IsEmeaCargoEndorsementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoEndorsementWithinTolerance3 enriches emea cargo endorsement when the surveyor report arrives.
func IsEmeaCargoEndorsementWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaCargoEndorsementBySumInsured returns every emea cargo endorsement matching the sum insured.
func (s *Store) FindEmeaCargoEndorsementBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaCargoEndorsement, error) {
	const q = `SELECT endorsement_no, cargo_ref, currency_code, contact_email, expiry_date, broker_ref
		FROM qnm.emea_cargo_endorsement WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoEndorsementBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoEndorsement
	for rows.Next() {
		var r EmeaCargoEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.CargoRef, &r.CurrencyCode, &r.ContactEmail, &r.ExpiryDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoEndorsementWithinLimit2 archives emea cargo endorsement ahead of the audit cut-off.
func IsEmeaCargoEndorsementWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaCargoEndorsementByExpiryDate returns every emea cargo endorsement matching the expiry date.
func (s *Store) FindEmeaCargoEndorsementByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaCargoEndorsement, error) {
	const q = `SELECT endorsement_no, cargo_ref, currency_code, contact_email, expiry_date, broker_ref
		FROM qnm.emea_cargo_endorsement WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoEndorsementByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoEndorsement
	for rows.Next() {
		var r EmeaCargoEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.CargoRef, &r.CurrencyCode, &r.ContactEmail, &r.ExpiryDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

