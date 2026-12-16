// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorerenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads offshore renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreRenewalByRenewalNo returns every offshore renewal matching the renewal no.
func (s *Store) FindOffshoreRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]OffshoreRenewal, error) {
	const q = `SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount
		FROM qnm.offshore_renewal WHERE renewal_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRenewal
	for rows.Next() {
		var r OffshoreRenewal
		if err := rows.Scan(&r.RenewalNo, &r.OffshoreRef, &r.Priority, &r.CreatedBy, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreRenewalWithinLimit3 archives offshore renewal for the claims handler queue.
func IsOffshoreRenewalWithinLimit3(amount float64, ceiling float64) bool {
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

// FindOffshoreRenewalByGrossAmount returns every offshore renewal matching the gross amount.
func (s *Store) FindOffshoreRenewalByGrossAmount(ctx context.Context, grossAmount float64) ([]OffshoreRenewal, error) {
	const q = `SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount
		FROM qnm.offshore_renewal WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRenewalByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRenewal
	for rows.Next() {
		var r OffshoreRenewal
		if err := rows.Scan(&r.RenewalNo, &r.OffshoreRef, &r.Priority, &r.CreatedBy, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreRenewalByPriority returns every offshore renewal matching the priority.
func (s *Store) FindOffshoreRenewalByPriority(ctx context.Context, priority int) ([]OffshoreRenewal, error) {
	const q = `SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount
		FROM qnm.offshore_renewal WHERE priority = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRenewalByPriority: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRenewal
	for rows.Next() {
		var r OffshoreRenewal
		if err := rows.Scan(&r.RenewalNo, &r.OffshoreRef, &r.Priority, &r.CreatedBy, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreRenewalByNetAmount returns every offshore renewal matching the net amount.
func (s *Store) FindOffshoreRenewalByNetAmount(ctx context.Context, netAmount float64) ([]OffshoreRenewal, error) {
	const q = `SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount
		FROM qnm.offshore_renewal WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRenewalByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRenewal
	for rows.Next() {
		var r OffshoreRenewal
		if err := rows.Scan(&r.RenewalNo, &r.OffshoreRef, &r.Priority, &r.CreatedBy, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreRenewalByExpiryDate returns every offshore renewal matching the expiry date.
func (s *Store) FindOffshoreRenewalByExpiryDate(ctx context.Context, expiryDate time.Time) ([]OffshoreRenewal, error) {
	const q = `SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount
		FROM qnm.offshore_renewal WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRenewalByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRenewal
	for rows.Next() {
		var r OffshoreRenewal
		if err := rows.Scan(&r.RenewalNo, &r.OffshoreRef, &r.Priority, &r.CreatedBy, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

