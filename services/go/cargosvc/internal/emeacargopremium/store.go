// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargopremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoPremiumByPremiumNo returns every emea cargo premium matching the premium no.
func (s *Store) FindEmeaCargoPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]EmeaCargoPremium, error) {
	const q = `SELECT premium_no, cargo_ref, priority, sum_insured, lien_flag, gross_amount
		FROM qnm.emea_cargo_premium WHERE premium_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPremium
	for rows.Next() {
		var r EmeaCargoPremium
		if err := rows.Scan(&r.PremiumNo, &r.CargoRef, &r.Priority, &r.SumInsured, &r.LienFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoPremiumWithinAppetite2 allocates emea cargo premium ahead of the audit cut-off.
func IsEmeaCargoPremiumWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoPremiumByLienFlag returns every emea cargo premium matching the lien flag.
func (s *Store) FindEmeaCargoPremiumByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaCargoPremium, error) {
	const q = `SELECT premium_no, cargo_ref, priority, sum_insured, lien_flag, gross_amount
		FROM qnm.emea_cargo_premium WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPremiumByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPremium
	for rows.Next() {
		var r EmeaCargoPremium
		if err := rows.Scan(&r.PremiumNo, &r.CargoRef, &r.Priority, &r.SumInsured, &r.LienFlag, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

