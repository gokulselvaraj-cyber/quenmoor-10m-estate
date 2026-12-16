// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitcommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitCommissionByCommissionNo returns every emea transit commission matching the commission no.
func (s *Store) FindEmeaTransitCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]EmeaTransitCommission, error) {
	const q = `SELECT commission_no, transit_ref, contact_email, updated_ts, status_code, gross_weight_kg
		FROM qnm.emea_transit_commission WHERE commission_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCommission
	for rows.Next() {
		var r EmeaTransitCommission
		if err := rows.Scan(&r.CommissionNo, &r.TransitRef, &r.ContactEmail, &r.UpdatedTs, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitCommissionByCurrencyCode returns every emea transit commission matching the currency code.
func (s *Store) FindEmeaTransitCommissionByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaTransitCommission, error) {
	const q = `SELECT commission_no, transit_ref, contact_email, updated_ts, status_code, gross_weight_kg
		FROM qnm.emea_transit_commission WHERE currency_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCommissionByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCommission
	for rows.Next() {
		var r EmeaTransitCommission
		if err := rows.Scan(&r.CommissionNo, &r.TransitRef, &r.ContactEmail, &r.UpdatedTs, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitCommissionByTransitRef returns every emea transit commission matching the transit ref.
func (s *Store) FindEmeaTransitCommissionByTransitRef(ctx context.Context, transitRef string) ([]EmeaTransitCommission, error) {
	const q = `SELECT commission_no, transit_ref, contact_email, updated_ts, status_code, gross_weight_kg
		FROM qnm.emea_transit_commission WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitCommissionByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitCommission
	for rows.Next() {
		var r EmeaTransitCommission
		if err := rows.Scan(&r.CommissionNo, &r.TransitRef, &r.ContactEmail, &r.UpdatedTs, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitCommissionWithinTolerance2 re-rates emea transit commission once the treaty year rolls over.
func IsEmeaTransitCommissionWithinTolerance2(amount float64, ceiling float64) bool {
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

