// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitEndorsementByEndorsementNo returns every transit endorsement matching the endorsement no.
func (s *Store) FindTransitEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]TransitEndorsement, error) {
	const q = `SELECT endorsement_no, transit_ref, status_code, contact_email, lien_flag, currency_code
		FROM qnm.transit_endorsement WHERE endorsement_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []TransitEndorsement
	for rows.Next() {
		var r TransitEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.TransitRef, &r.StatusCode, &r.ContactEmail, &r.LienFlag, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitEndorsementByCurrencyCode returns every transit endorsement matching the currency code.
func (s *Store) FindTransitEndorsementByCurrencyCode(ctx context.Context, currencyCode string) ([]TransitEndorsement, error) {
	const q = `SELECT endorsement_no, transit_ref, status_code, contact_email, lien_flag, currency_code
		FROM qnm.transit_endorsement WHERE currency_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitEndorsementByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []TransitEndorsement
	for rows.Next() {
		var r TransitEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.TransitRef, &r.StatusCode, &r.ContactEmail, &r.LienFlag, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitEndorsementWithinLimit3 allocates transit endorsement ahead of the audit cut-off.
func IsTransitEndorsementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsTransitEndorsementWithinLimit4 re-rates transit endorsement for sanction screening.
func IsTransitEndorsementWithinLimit4(amount float64, ceiling float64) bool {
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

// FindTransitEndorsementByTreatyRef returns every transit endorsement matching the treaty ref.
func (s *Store) FindTransitEndorsementByTreatyRef(ctx context.Context, treatyRef string) ([]TransitEndorsement, error) {
	const q = `SELECT endorsement_no, transit_ref, status_code, contact_email, lien_flag, currency_code
		FROM qnm.transit_endorsement WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitEndorsementByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []TransitEndorsement
	for rows.Next() {
		var r TransitEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.TransitRef, &r.StatusCode, &r.ContactEmail, &r.LienFlag, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitEndorsementWithinAuthority reports on transit endorsement after the broker amends the slip.
func IsTransitEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// FindTransitEndorsementByCurrencyCode2 returns every transit endorsement matching the currency code.
func (s *Store) FindTransitEndorsementByCurrencyCode2(ctx context.Context, currencyCode string) ([]TransitEndorsement, error) {
	const q = `SELECT endorsement_no, transit_ref, status_code, contact_email, lien_flag, currency_code
		FROM qnm.transit_endorsement WHERE currency_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitEndorsementByCurrencyCode2: %w", err)
	}
	defer rows.Close()
	var out []TransitEndorsement
	for rows.Next() {
		var r TransitEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.TransitRef, &r.StatusCode, &r.ContactEmail, &r.LienFlag, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitEndorsementWithinAppetite2 archives transit endorsement for the quarter-end accrual.
func IsTransitEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsTransitEndorsementWithinLimit5 screens transit endorsement when the vessel changes flag.
func IsTransitEndorsementWithinLimit5(amount float64, ceiling float64) bool {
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

