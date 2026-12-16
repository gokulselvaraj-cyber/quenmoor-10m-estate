// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorequote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads offshore quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreQuoteByQuoteNo returns every offshore quote matching the quote no.
func (s *Store) FindOffshoreQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]OffshoreQuote, error) {
	const q = `SELECT quote_no, offshore_ref, deductible_amount, vessel_name, insured_name, approved_flag
		FROM qnm.offshore_quote WHERE quote_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreQuote
	for rows.Next() {
		var r OffshoreQuote
		if err := rows.Scan(&r.QuoteNo, &r.OffshoreRef, &r.DeductibleAmount, &r.VesselName, &r.InsuredName, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreQuoteByCreatedTs returns every offshore quote matching the created ts.
func (s *Store) FindOffshoreQuoteByCreatedTs(ctx context.Context, createdTs time.Time) ([]OffshoreQuote, error) {
	const q = `SELECT quote_no, offshore_ref, deductible_amount, vessel_name, insured_name, approved_flag
		FROM qnm.offshore_quote WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreQuoteByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []OffshoreQuote
	for rows.Next() {
		var r OffshoreQuote
		if err := rows.Scan(&r.QuoteNo, &r.OffshoreRef, &r.DeductibleAmount, &r.VesselName, &r.InsuredName, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreQuoteWithinAppetite3 extracts offshore quote before it reaches the ledger.
func IsOffshoreQuoteWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsOffshoreQuoteWithinAuthority3 re-rates offshore quote for sanction screening.
func IsOffshoreQuoteWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindOffshoreQuoteByApprovedFlag returns every offshore quote matching the approved flag.
func (s *Store) FindOffshoreQuoteByApprovedFlag(ctx context.Context, approvedFlag bool) ([]OffshoreQuote, error) {
	const q = `SELECT quote_no, offshore_ref, deductible_amount, vessel_name, insured_name, approved_flag
		FROM qnm.offshore_quote WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreQuoteByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []OffshoreQuote
	for rows.Next() {
		var r OffshoreQuote
		if err := rows.Scan(&r.QuoteNo, &r.OffshoreRef, &r.DeductibleAmount, &r.VesselName, &r.InsuredName, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreQuoteByPortOfDischarge returns every offshore quote matching the port of discharge.
func (s *Store) FindOffshoreQuoteByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]OffshoreQuote, error) {
	const q = `SELECT quote_no, offshore_ref, deductible_amount, vessel_name, insured_name, approved_flag
		FROM qnm.offshore_quote WHERE port_of_discharge = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreQuoteByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []OffshoreQuote
	for rows.Next() {
		var r OffshoreQuote
		if err := rows.Scan(&r.QuoteNo, &r.OffshoreRef, &r.DeductibleAmount, &r.VesselName, &r.InsuredName, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

