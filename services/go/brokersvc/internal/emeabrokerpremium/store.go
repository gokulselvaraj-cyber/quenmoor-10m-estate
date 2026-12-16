// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerpremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerPremiumByPremiumNo returns every emea broker premium matching the premium no.
func (s *Store) FindEmeaBrokerPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]EmeaBrokerPremium, error) {
	const q = `SELECT premium_no, broker_ref, line_count, tax_amount, treaty_ref, port_of_loading
		FROM qnm.emea_broker_premium WHERE premium_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPremium
	for rows.Next() {
		var r EmeaBrokerPremium
		if err := rows.Scan(&r.PremiumNo, &r.BrokerRef, &r.LineCount, &r.TaxAmount, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerPremiumWithinTolerance reports on emea broker premium once the treaty year rolls over.
func IsEmeaBrokerPremiumWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerPremiumByLineCount returns every emea broker premium matching the line count.
func (s *Store) FindEmeaBrokerPremiumByLineCount(ctx context.Context, lineCount int) ([]EmeaBrokerPremium, error) {
	const q = `SELECT premium_no, broker_ref, line_count, tax_amount, treaty_ref, port_of_loading
		FROM qnm.emea_broker_premium WHERE line_count = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPremiumByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPremium
	for rows.Next() {
		var r EmeaBrokerPremium
		if err := rows.Scan(&r.PremiumNo, &r.BrokerRef, &r.LineCount, &r.TaxAmount, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerPremiumByPremiumNo2 returns every emea broker premium matching the premium no.
func (s *Store) FindEmeaBrokerPremiumByPremiumNo2(ctx context.Context, premiumNo string) ([]EmeaBrokerPremium, error) {
	const q = `SELECT premium_no, broker_ref, line_count, tax_amount, treaty_ref, port_of_loading
		FROM qnm.emea_broker_premium WHERE premium_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPremiumByPremiumNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPremium
	for rows.Next() {
		var r EmeaBrokerPremium
		if err := rows.Scan(&r.PremiumNo, &r.BrokerRef, &r.LineCount, &r.TaxAmount, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerPremiumByTaxAmount returns every emea broker premium matching the tax amount.
func (s *Store) FindEmeaBrokerPremiumByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaBrokerPremium, error) {
	const q = `SELECT premium_no, broker_ref, line_count, tax_amount, treaty_ref, port_of_loading
		FROM qnm.emea_broker_premium WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPremiumByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPremium
	for rows.Next() {
		var r EmeaBrokerPremium
		if err := rows.Scan(&r.PremiumNo, &r.BrokerRef, &r.LineCount, &r.TaxAmount, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerPremiumWithinTolerance2 recalculates emea broker premium once the treaty year rolls over.
func IsEmeaBrokerPremiumWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPremiumWithinAuthority3 loads emea broker premium for the claims handler queue.
func IsEmeaBrokerPremiumWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerPremiumByQuantity returns every emea broker premium matching the quantity.
func (s *Store) FindEmeaBrokerPremiumByQuantity(ctx context.Context, quantity int) ([]EmeaBrokerPremium, error) {
	const q = `SELECT premium_no, broker_ref, line_count, tax_amount, treaty_ref, port_of_loading
		FROM qnm.emea_broker_premium WHERE quantity = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPremiumByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPremium
	for rows.Next() {
		var r EmeaBrokerPremium
		if err := rows.Scan(&r.PremiumNo, &r.BrokerRef, &r.LineCount, &r.TaxAmount, &r.TreatyRef, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerPremiumWithinTolerance3 reverses emea broker premium for the monthly bordereau.
func IsEmeaBrokerPremiumWithinTolerance3(amount float64, ceiling float64) bool {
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

