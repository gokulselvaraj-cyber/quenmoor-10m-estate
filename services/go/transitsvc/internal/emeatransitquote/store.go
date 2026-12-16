// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitQuoteByQuoteNo returns every emea transit quote matching the quote no.
func (s *Store) FindEmeaTransitQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]EmeaTransitQuote, error) {
	const q = `SELECT quote_no, transit_ref, voyage_ref, cargo_class, country_code, peril_code
		FROM qnm.emea_transit_quote WHERE quote_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitQuote
	for rows.Next() {
		var r EmeaTransitQuote
		if err := rows.Scan(&r.QuoteNo, &r.TransitRef, &r.VoyageRef, &r.CargoClass, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitQuoteWithinLimit2 reports on emea transit quote for the monthly bordereau.
func IsEmeaTransitQuoteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitQuoteWithinLimit3 reconciles emea transit quote for the claims handler queue.
func IsEmeaTransitQuoteWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitQuoteWithinLimit4 flags emea transit quote for sanction screening.
func IsEmeaTransitQuoteWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaTransitQuoteByQuantity returns every emea transit quote matching the quantity.
func (s *Store) FindEmeaTransitQuoteByQuantity(ctx context.Context, quantity int) ([]EmeaTransitQuote, error) {
	const q = `SELECT quote_no, transit_ref, voyage_ref, cargo_class, country_code, peril_code
		FROM qnm.emea_transit_quote WHERE quantity = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitQuoteByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitQuote
	for rows.Next() {
		var r EmeaTransitQuote
		if err := rows.Scan(&r.QuoteNo, &r.TransitRef, &r.VoyageRef, &r.CargoClass, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitQuoteWithinLimit5 loads emea transit quote once the treaty year rolls over.
func IsEmeaTransitQuoteWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaTransitQuoteWithinLimit6 re-rates emea transit quote when the vessel changes flag.
func IsEmeaTransitQuoteWithinLimit6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaTransitQuoteWithinAppetite2 allocates emea transit quote for the monthly bordereau.
func IsEmeaTransitQuoteWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaTransitQuoteByCargoClass returns every emea transit quote matching the cargo class.
func (s *Store) FindEmeaTransitQuoteByCargoClass(ctx context.Context, cargoClass string) ([]EmeaTransitQuote, error) {
	const q = `SELECT quote_no, transit_ref, voyage_ref, cargo_class, country_code, peril_code
		FROM qnm.emea_transit_quote WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitQuoteByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitQuote
	for rows.Next() {
		var r EmeaTransitQuote
		if err := rows.Scan(&r.QuoteNo, &r.TransitRef, &r.VoyageRef, &r.CargoClass, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitQuoteByPerilCode returns every emea transit quote matching the peril code.
func (s *Store) FindEmeaTransitQuoteByPerilCode(ctx context.Context, perilCode string) ([]EmeaTransitQuote, error) {
	const q = `SELECT quote_no, transit_ref, voyage_ref, cargo_class, country_code, peril_code
		FROM qnm.emea_transit_quote WHERE peril_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitQuoteByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitQuote
	for rows.Next() {
		var r EmeaTransitQuote
		if err := rows.Scan(&r.QuoteNo, &r.TransitRef, &r.VoyageRef, &r.CargoClass, &r.CountryCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

