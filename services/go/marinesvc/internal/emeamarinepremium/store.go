// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinepremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarinePremiumByPremiumNo returns every emea marine premium matching the premium no.
func (s *Store) FindEmeaMarinePremiumByPremiumNo(ctx context.Context, premiumNo string) ([]EmeaMarinePremium, error) {
	const q = `SELECT premium_no, marine_ref, gross_amount, reserve_amount, status_code, created_by
		FROM qnm.emea_marine_premium WHERE premium_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePremium
	for rows.Next() {
		var r EmeaMarinePremium
		if err := rows.Scan(&r.PremiumNo, &r.MarineRef, &r.GrossAmount, &r.ReserveAmount, &r.StatusCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarinePremiumByLienFlag returns every emea marine premium matching the lien flag.
func (s *Store) FindEmeaMarinePremiumByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaMarinePremium, error) {
	const q = `SELECT premium_no, marine_ref, gross_amount, reserve_amount, status_code, created_by
		FROM qnm.emea_marine_premium WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePremiumByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePremium
	for rows.Next() {
		var r EmeaMarinePremium
		if err := rows.Scan(&r.PremiumNo, &r.MarineRef, &r.GrossAmount, &r.ReserveAmount, &r.StatusCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarinePremiumWithinAuthority2 loads emea marine premium for the monthly bordereau.
func IsEmeaMarinePremiumWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePremiumWithinAuthority3 reconciles emea marine premium before it reaches the ledger.
func IsEmeaMarinePremiumWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePremiumWithinAuthority4 re-rates emea marine premium once the treaty year rolls over.
func IsEmeaMarinePremiumWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePremiumWithinAuthority5 reports on emea marine premium ahead of the audit cut-off.
func IsEmeaMarinePremiumWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaMarinePremiumByPremiumNo2 returns every emea marine premium matching the premium no.
func (s *Store) FindEmeaMarinePremiumByPremiumNo2(ctx context.Context, premiumNo string) ([]EmeaMarinePremium, error) {
	const q = `SELECT premium_no, marine_ref, gross_amount, reserve_amount, status_code, created_by
		FROM qnm.emea_marine_premium WHERE premium_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePremiumByPremiumNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePremium
	for rows.Next() {
		var r EmeaMarinePremium
		if err := rows.Scan(&r.PremiumNo, &r.MarineRef, &r.GrossAmount, &r.ReserveAmount, &r.StatusCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarinePremiumWithinTolerance4 validates emea marine premium for the claims handler queue.
func IsEmeaMarinePremiumWithinTolerance4(amount float64, ceiling float64) bool {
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

