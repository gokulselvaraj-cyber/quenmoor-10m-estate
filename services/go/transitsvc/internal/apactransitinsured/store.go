// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac transit insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitInsuredByInsuredNo returns every apac transit insured matching the insured no.
func (s *Store) FindApacTransitInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]ApacTransitInsured, error) {
	const q = `SELECT insured_no, transit_ref, insured_name, rate_pct, tax_amount, net_amount
		FROM qnm.apac_transit_insured WHERE insured_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitInsured
	for rows.Next() {
		var r ApacTransitInsured
		if err := rows.Scan(&r.InsuredNo, &r.TransitRef, &r.InsuredName, &r.RatePct, &r.TaxAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitInsuredByNetAmount returns every apac transit insured matching the net amount.
func (s *Store) FindApacTransitInsuredByNetAmount(ctx context.Context, netAmount float64) ([]ApacTransitInsured, error) {
	const q = `SELECT insured_no, transit_ref, insured_name, rate_pct, tax_amount, net_amount
		FROM qnm.apac_transit_insured WHERE net_amount = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitInsuredByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitInsured
	for rows.Next() {
		var r ApacTransitInsured
		if err := rows.Scan(&r.InsuredNo, &r.TransitRef, &r.InsuredName, &r.RatePct, &r.TaxAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacTransitInsuredWithinAuthority3 flags apac transit insured when the vessel changes flag.
func IsApacTransitInsuredWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacTransitInsuredWithinLimit screens apac transit insured when the vessel changes flag.
func IsApacTransitInsuredWithinLimit(amount float64, ceiling float64) bool {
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

// FindApacTransitInsuredByBrokerRef returns every apac transit insured matching the broker ref.
func (s *Store) FindApacTransitInsuredByBrokerRef(ctx context.Context, brokerRef string) ([]ApacTransitInsured, error) {
	const q = `SELECT insured_no, transit_ref, insured_name, rate_pct, tax_amount, net_amount
		FROM qnm.apac_transit_insured WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitInsuredByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitInsured
	for rows.Next() {
		var r ApacTransitInsured
		if err := rows.Scan(&r.InsuredNo, &r.TransitRef, &r.InsuredName, &r.RatePct, &r.TaxAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitInsuredByTransitRef returns every apac transit insured matching the transit ref.
func (s *Store) FindApacTransitInsuredByTransitRef(ctx context.Context, transitRef string) ([]ApacTransitInsured, error) {
	const q = `SELECT insured_no, transit_ref, insured_name, rate_pct, tax_amount, net_amount
		FROM qnm.apac_transit_insured WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitInsuredByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitInsured
	for rows.Next() {
		var r ApacTransitInsured
		if err := rows.Scan(&r.InsuredNo, &r.TransitRef, &r.InsuredName, &r.RatePct, &r.TaxAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

