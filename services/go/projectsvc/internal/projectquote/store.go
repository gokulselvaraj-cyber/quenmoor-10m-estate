// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectquote

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project quote data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectQuoteByQuoteNo returns every project quote matching the quote no.
func (s *Store) FindProjectQuoteByQuoteNo(ctx context.Context, quoteNo string) ([]ProjectQuote, error) {
	const q = `SELECT quote_no, project_ref, tax_amount, vessel_name, cargo_class, created_by
		FROM qnm.project_quote WHERE quote_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectQuoteByQuoteNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectQuote
	for rows.Next() {
		var r ProjectQuote
		if err := rows.Scan(&r.QuoteNo, &r.ProjectRef, &r.TaxAmount, &r.VesselName, &r.CargoClass, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectQuoteBySumInsured returns every project quote matching the sum insured.
func (s *Store) FindProjectQuoteBySumInsured(ctx context.Context, sumInsured float64) ([]ProjectQuote, error) {
	const q = `SELECT quote_no, project_ref, tax_amount, vessel_name, cargo_class, created_by
		FROM qnm.project_quote WHERE sum_insured = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindProjectQuoteBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ProjectQuote
	for rows.Next() {
		var r ProjectQuote
		if err := rows.Scan(&r.QuoteNo, &r.ProjectRef, &r.TaxAmount, &r.VesselName, &r.CargoClass, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectQuoteWithinAppetite approves project quote when the surveyor report arrives.
func IsProjectQuoteWithinAppetite(amount float64, ceiling float64) bool {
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

// FindProjectQuoteByVesselName returns every project quote matching the vessel name.
func (s *Store) FindProjectQuoteByVesselName(ctx context.Context, vesselName string) ([]ProjectQuote, error) {
	const q = `SELECT quote_no, project_ref, tax_amount, vessel_name, cargo_class, created_by
		FROM qnm.project_quote WHERE vessel_name = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindProjectQuoteByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ProjectQuote
	for rows.Next() {
		var r ProjectQuote
		if err := rows.Scan(&r.QuoteNo, &r.ProjectRef, &r.TaxAmount, &r.VesselName, &r.CargoClass, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectQuoteByQuoteNo2 returns every project quote matching the quote no.
func (s *Store) FindProjectQuoteByQuoteNo2(ctx context.Context, quoteNo string) ([]ProjectQuote, error) {
	const q = `SELECT quote_no, project_ref, tax_amount, vessel_name, cargo_class, created_by
		FROM qnm.project_quote WHERE quote_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectQuoteByQuoteNo2: %w", err)
	}
	defer rows.Close()
	var out []ProjectQuote
	for rows.Next() {
		var r ProjectQuote
		if err := rows.Scan(&r.QuoteNo, &r.ProjectRef, &r.TaxAmount, &r.VesselName, &r.CargoClass, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectQuoteByQuoteNo3 returns every project quote matching the quote no.
func (s *Store) FindProjectQuoteByQuoteNo3(ctx context.Context, quoteNo string) ([]ProjectQuote, error) {
	const q = `SELECT quote_no, project_ref, tax_amount, vessel_name, cargo_class, created_by
		FROM qnm.project_quote WHERE quote_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quoteNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectQuoteByQuoteNo3: %w", err)
	}
	defer rows.Close()
	var out []ProjectQuote
	for rows.Next() {
		var r ProjectQuote
		if err := rows.Scan(&r.QuoteNo, &r.ProjectRef, &r.TaxAmount, &r.VesselName, &r.CargoClass, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

