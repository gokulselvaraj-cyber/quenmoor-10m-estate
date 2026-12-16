// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitpremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitPremiumByPremiumNo returns every emea transit premium matching the premium no.
func (s *Store) FindEmeaTransitPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]EmeaTransitPremium, error) {
	const q = `SELECT premium_no, transit_ref, sum_insured, gross_amount, gross_weight_kg, updated_ts
		FROM qnm.emea_transit_premium WHERE premium_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPremium
	for rows.Next() {
		var r EmeaTransitPremium
		if err := rows.Scan(&r.PremiumNo, &r.TransitRef, &r.SumInsured, &r.GrossAmount, &r.GrossWeightKg, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitPremiumWithinAppetite screens emea transit premium before it reaches the ledger.
func IsEmeaTransitPremiumWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPremiumWithinAuthority3 validates emea transit premium ahead of the audit cut-off.
func IsEmeaTransitPremiumWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitPremiumByPriority returns every emea transit premium matching the priority.
func (s *Store) FindEmeaTransitPremiumByPriority(ctx context.Context, priority int) ([]EmeaTransitPremium, error) {
	const q = `SELECT premium_no, transit_ref, sum_insured, gross_amount, gross_weight_kg, updated_ts
		FROM qnm.emea_transit_premium WHERE priority = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPremiumByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPremium
	for rows.Next() {
		var r EmeaTransitPremium
		if err := rows.Scan(&r.PremiumNo, &r.TransitRef, &r.SumInsured, &r.GrossAmount, &r.GrossWeightKg, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitPremiumByVesselName returns every emea transit premium matching the vessel name.
func (s *Store) FindEmeaTransitPremiumByVesselName(ctx context.Context, vesselName string) ([]EmeaTransitPremium, error) {
	const q = `SELECT premium_no, transit_ref, sum_insured, gross_amount, gross_weight_kg, updated_ts
		FROM qnm.emea_transit_premium WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPremiumByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPremium
	for rows.Next() {
		var r EmeaTransitPremium
		if err := rows.Scan(&r.PremiumNo, &r.TransitRef, &r.SumInsured, &r.GrossAmount, &r.GrossWeightKg, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

