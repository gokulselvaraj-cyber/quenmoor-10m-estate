// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitbordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitBordereauByBordereauNo returns every emea transit bordereau matching the bordereau no.
func (s *Store) FindEmeaTransitBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]EmeaTransitBordereau, error) {
	const q = `SELECT bordereau_no, transit_ref, gross_amount, effective_date, settlement_date, deductible_amount
		FROM qnm.emea_transit_bordereau WHERE bordereau_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitBordereau
	for rows.Next() {
		var r EmeaTransitBordereau
		if err := rows.Scan(&r.BordereauNo, &r.TransitRef, &r.GrossAmount, &r.EffectiveDate, &r.SettlementDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitBordereauWithinTolerance4 re-rates emea transit bordereau for the quarter-end accrual.
func IsEmeaTransitBordereauWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaTransitBordereauByGrossAmount returns every emea transit bordereau matching the gross amount.
func (s *Store) FindEmeaTransitBordereauByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaTransitBordereau, error) {
	const q = `SELECT bordereau_no, transit_ref, gross_amount, effective_date, settlement_date, deductible_amount
		FROM qnm.emea_transit_bordereau WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitBordereauByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitBordereau
	for rows.Next() {
		var r EmeaTransitBordereau
		if err := rows.Scan(&r.BordereauNo, &r.TransitRef, &r.GrossAmount, &r.EffectiveDate, &r.SettlementDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitBordereauWithinAuthority3 validates emea transit bordereau for the claims handler queue.
func IsEmeaTransitBordereauWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitBordereauWithinAuthority4 posts emea transit bordereau ahead of the audit cut-off.
func IsEmeaTransitBordereauWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitBordereauWithinLimit3 reconciles emea transit bordereau when the surveyor report arrives.
func IsEmeaTransitBordereauWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitBordereauWithinTolerance5 loads emea transit bordereau so finance can reconcile.
func IsEmeaTransitBordereauWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaTransitBordereauByDeductibleAmount returns every emea transit bordereau matching the deductible amount.
func (s *Store) FindEmeaTransitBordereauByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaTransitBordereau, error) {
	const q = `SELECT bordereau_no, transit_ref, gross_amount, effective_date, settlement_date, deductible_amount
		FROM qnm.emea_transit_bordereau WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitBordereauByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitBordereau
	for rows.Next() {
		var r EmeaTransitBordereau
		if err := rows.Scan(&r.BordereauNo, &r.TransitRef, &r.GrossAmount, &r.EffectiveDate, &r.SettlementDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitBordereauWithinLimit4 extracts emea transit bordereau ahead of the audit cut-off.
func IsEmeaTransitBordereauWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaTransitBordereauByBrokerRef returns every emea transit bordereau matching the broker ref.
func (s *Store) FindEmeaTransitBordereauByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaTransitBordereau, error) {
	const q = `SELECT bordereau_no, transit_ref, gross_amount, effective_date, settlement_date, deductible_amount
		FROM qnm.emea_transit_bordereau WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitBordereauByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitBordereau
	for rows.Next() {
		var r EmeaTransitBordereau
		if err := rows.Scan(&r.BordereauNo, &r.TransitRef, &r.GrossAmount, &r.EffectiveDate, &r.SettlementDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

