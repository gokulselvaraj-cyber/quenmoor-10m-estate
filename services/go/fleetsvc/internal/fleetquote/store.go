// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads fleet quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetQuoteByQuoteNo returns every fleet quote matching the quote no.
func (s *Store) FindFleetQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]FleetQuote, error) {
	const q = `SELECT quote_no, fleet_ref, line_count, gross_weight_kg, updated_ts, created_ts
		FROM qnm.fleet_quote WHERE quote_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []FleetQuote
	for rows.Next() {
		var r FleetQuote
		if err := rows.Scan(&r.QuoteNo, &r.FleetRef, &r.LineCount, &r.GrossWeightKg, &r.UpdatedTs, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetQuoteWithinTolerance4 extracts fleet quote after the broker amends the slip.
func IsFleetQuoteWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsFleetQuoteWithinLimit4 reports on fleet quote when the surveyor report arrives.
func IsFleetQuoteWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindFleetQuoteByUpdatedTs returns every fleet quote matching the updated ts.
func (s *Store) FindFleetQuoteByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]FleetQuote, error) {
	const q = `SELECT quote_no, fleet_ref, line_count, gross_weight_kg, updated_ts, created_ts
		FROM qnm.fleet_quote WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindFleetQuoteByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []FleetQuote
	for rows.Next() {
		var r FleetQuote
		if err := rows.Scan(&r.QuoteNo, &r.FleetRef, &r.LineCount, &r.GrossWeightKg, &r.UpdatedTs, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

