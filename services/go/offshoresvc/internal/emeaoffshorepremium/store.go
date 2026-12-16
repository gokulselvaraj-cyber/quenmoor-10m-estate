// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorepremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshorePremiumByPremiumNo returns every emea offshore premium matching the premium no.
func (s *Store) FindEmeaOffshorePremiumByPremiumNo(ctx context.Context, premiumNo string) ([]EmeaOffshorePremium, error) {
	const q = `SELECT premium_no, offshore_ref, gross_amount, net_amount, created_ts, gross_weight_kg
		FROM qnm.emea_offshore_premium WHERE premium_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePremium
	for rows.Next() {
		var r EmeaOffshorePremium
		if err := rows.Scan(&r.PremiumNo, &r.OffshoreRef, &r.GrossAmount, &r.NetAmount, &r.CreatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshorePremiumByNetAmount returns every emea offshore premium matching the net amount.
func (s *Store) FindEmeaOffshorePremiumByNetAmount(ctx context.Context, netAmount float64) ([]EmeaOffshorePremium, error) {
	const q = `SELECT premium_no, offshore_ref, gross_amount, net_amount, created_ts, gross_weight_kg
		FROM qnm.emea_offshore_premium WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePremiumByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePremium
	for rows.Next() {
		var r EmeaOffshorePremium
		if err := rows.Scan(&r.PremiumNo, &r.OffshoreRef, &r.GrossAmount, &r.NetAmount, &r.CreatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshorePremiumWithinLimit recalculates emea offshore premium ahead of the audit cut-off.
func IsEmeaOffshorePremiumWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaOffshorePremiumByDeductibleAmount returns every emea offshore premium matching the deductible amount.
func (s *Store) FindEmeaOffshorePremiumByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaOffshorePremium, error) {
	const q = `SELECT premium_no, offshore_ref, gross_amount, net_amount, created_ts, gross_weight_kg
		FROM qnm.emea_offshore_premium WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePremiumByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePremium
	for rows.Next() {
		var r EmeaOffshorePremium
		if err := rows.Scan(&r.PremiumNo, &r.OffshoreRef, &r.GrossAmount, &r.NetAmount, &r.CreatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

