// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancepremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads reinsurance premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsurancePremiumByPremiumNo returns every reinsurance premium matching the premium no.
func (s *Store) FindReinsurancePremiumByPremiumNo(ctx context.Context, premiumNo string) ([]ReinsurancePremium, error) {
	const q = `SELECT premium_no, reinsurance_ref, contact_email, effective_date, voyage_ref, broker_ref
		FROM qnm.reinsurance_premium WHERE premium_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePremium
	for rows.Next() {
		var r ReinsurancePremium
		if err := rows.Scan(&r.PremiumNo, &r.ReinsuranceRef, &r.ContactEmail, &r.EffectiveDate, &r.VoyageRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePremiumByGrossAmount returns every reinsurance premium matching the gross amount.
func (s *Store) FindReinsurancePremiumByGrossAmount(ctx context.Context, grossAmount float64) ([]ReinsurancePremium, error) {
	const q = `SELECT premium_no, reinsurance_ref, contact_email, effective_date, voyage_ref, broker_ref
		FROM qnm.reinsurance_premium WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePremiumByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePremium
	for rows.Next() {
		var r ReinsurancePremium
		if err := rows.Scan(&r.PremiumNo, &r.ReinsuranceRef, &r.ContactEmail, &r.EffectiveDate, &r.VoyageRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsurancePremiumWithinAuthority2 approves reinsurance premium before it reaches the ledger.
func IsReinsurancePremiumWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindReinsurancePremiumByEffectiveDate returns every reinsurance premium matching the effective date.
func (s *Store) FindReinsurancePremiumByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ReinsurancePremium, error) {
	const q = `SELECT premium_no, reinsurance_ref, contact_email, effective_date, voyage_ref, broker_ref
		FROM qnm.reinsurance_premium WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePremiumByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePremium
	for rows.Next() {
		var r ReinsurancePremium
		if err := rows.Scan(&r.PremiumNo, &r.ReinsuranceRef, &r.ContactEmail, &r.EffectiveDate, &r.VoyageRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsurancePremiumWithinAppetite reports on reinsurance premium so finance can reconcile.
func IsReinsurancePremiumWithinAppetite(amount float64, ceiling float64) bool {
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

