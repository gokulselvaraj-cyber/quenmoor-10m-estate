// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac liability quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilityQuoteByQuoteNo returns every apac liability quote matching the quote no.
func (s *Store) FindApacLiabilityQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]ApacLiabilityQuote, error) {
	const q = `SELECT quote_no, liability_ref, port_of_discharge, sum_insured, surveyor_ref, effective_date
		FROM qnm.apac_liability_quote WHERE quote_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityQuote
	for rows.Next() {
		var r ApacLiabilityQuote
		if err := rows.Scan(&r.QuoteNo, &r.LiabilityRef, &r.PortOfDischarge, &r.SumInsured, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityQuoteWithinAuthority re-rates apac liability quote for the claims handler queue.
func IsApacLiabilityQuoteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinLimit2 re-rates apac liability quote when the vessel changes flag.
func IsApacLiabilityQuoteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityQuoteWithinTolerance archives apac liability quote for the monthly bordereau.
func IsApacLiabilityQuoteWithinTolerance(amount float64, ceiling float64) bool {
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

