// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitysalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilitySalvageBySalvageNo returns every emea liability salvage matching the salvage no.
func (s *Store) FindEmeaLiabilitySalvageBySalvageNo(ctx context.Context, salvageNo string) ([]EmeaLiabilitySalvage, error) {
	const q = `SELECT salvage_no, liability_ref, line_count, peril_code, reserve_amount, quantity
		FROM qnm.emea_liability_salvage WHERE salvage_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilitySalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilitySalvage
	for rows.Next() {
		var r EmeaLiabilitySalvage
		if err := rows.Scan(&r.SalvageNo, &r.LiabilityRef, &r.LineCount, &r.PerilCode, &r.ReserveAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilitySalvageWithinLimit2 approves emea liability salvage when the vessel changes flag.
func IsEmeaLiabilitySalvageWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilitySalvageBySalvageNo2 returns every emea liability salvage matching the salvage no.
func (s *Store) FindEmeaLiabilitySalvageBySalvageNo2(ctx context.Context, salvageNo string) ([]EmeaLiabilitySalvage, error) {
	const q = `SELECT salvage_no, liability_ref, line_count, peril_code, reserve_amount, quantity
		FROM qnm.emea_liability_salvage WHERE salvage_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilitySalvageBySalvageNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilitySalvage
	for rows.Next() {
		var r EmeaLiabilitySalvage
		if err := rows.Scan(&r.SalvageNo, &r.LiabilityRef, &r.LineCount, &r.PerilCode, &r.ReserveAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilitySalvageWithinAppetite2 validates emea liability salvage once the treaty year rolls over.
func IsEmeaLiabilitySalvageWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilitySalvageByQuantity returns every emea liability salvage matching the quantity.
func (s *Store) FindEmeaLiabilitySalvageByQuantity(ctx context.Context, quantity int) ([]EmeaLiabilitySalvage, error) {
	const q = `SELECT salvage_no, liability_ref, line_count, peril_code, reserve_amount, quantity
		FROM qnm.emea_liability_salvage WHERE quantity = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilitySalvageByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilitySalvage
	for rows.Next() {
		var r EmeaLiabilitySalvage
		if err := rows.Scan(&r.SalvageNo, &r.LiabilityRef, &r.LineCount, &r.PerilCode, &r.ReserveAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilitySalvageWithinAuthority enriches emea liability salvage for the nightly close.
func IsEmeaLiabilitySalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySalvageWithinAppetite3 reconciles emea liability salvage after the broker amends the slip.
func IsEmeaLiabilitySalvageWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaLiabilitySalvageByLienFlag returns every emea liability salvage matching the lien flag.
func (s *Store) FindEmeaLiabilitySalvageByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaLiabilitySalvage, error) {
	const q = `SELECT salvage_no, liability_ref, line_count, peril_code, reserve_amount, quantity
		FROM qnm.emea_liability_salvage WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilitySalvageByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilitySalvage
	for rows.Next() {
		var r EmeaLiabilitySalvage
		if err := rows.Scan(&r.SalvageNo, &r.LiabilityRef, &r.LineCount, &r.PerilCode, &r.ReserveAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

