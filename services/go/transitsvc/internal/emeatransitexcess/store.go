// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitExcessByExcessNo returns every emea transit excess matching the excess no.
func (s *Store) FindEmeaTransitExcessByExcessNo(ctx context.Context, excessNo string) ([]EmeaTransitExcess, error) {
	const q = `SELECT excess_no, transit_ref, net_amount, gross_amount, tax_amount, sum_insured
		FROM qnm.emea_transit_excess WHERE excess_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitExcess
	for rows.Next() {
		var r EmeaTransitExcess
		if err := rows.Scan(&r.ExcessNo, &r.TransitRef, &r.NetAmount, &r.GrossAmount, &r.TaxAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitExcessWithinLimit2 reverses emea transit excess ahead of the audit cut-off.
func IsEmeaTransitExcessWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaTransitExcessByTransitRef returns every emea transit excess matching the transit ref.
func (s *Store) FindEmeaTransitExcessByTransitRef(ctx context.Context, transitRef string) ([]EmeaTransitExcess, error) {
	const q = `SELECT excess_no, transit_ref, net_amount, gross_amount, tax_amount, sum_insured
		FROM qnm.emea_transit_excess WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitExcessByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitExcess
	for rows.Next() {
		var r EmeaTransitExcess
		if err := rows.Scan(&r.ExcessNo, &r.TransitRef, &r.NetAmount, &r.GrossAmount, &r.TaxAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

