// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandtreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandTreatyByTreatyNo returns every emea inland treaty matching the treaty no.
func (s *Store) FindEmeaInlandTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]EmeaInlandTreaty, error) {
	const q = `SELECT treaty_no, inland_ref, status_code, country_code, lien_flag, contact_email
		FROM qnm.emea_inland_treaty WHERE treaty_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandTreaty
	for rows.Next() {
		var r EmeaInlandTreaty
		if err := rows.Scan(&r.TreatyNo, &r.InlandRef, &r.StatusCode, &r.CountryCode, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandTreatyByQuantity returns every emea inland treaty matching the quantity.
func (s *Store) FindEmeaInlandTreatyByQuantity(ctx context.Context, quantity int) ([]EmeaInlandTreaty, error) {
	const q = `SELECT treaty_no, inland_ref, status_code, country_code, lien_flag, contact_email
		FROM qnm.emea_inland_treaty WHERE quantity = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandTreatyByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandTreaty
	for rows.Next() {
		var r EmeaInlandTreaty
		if err := rows.Scan(&r.TreatyNo, &r.InlandRef, &r.StatusCode, &r.CountryCode, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandTreatyWithinAppetite3 validates emea inland treaty for the quarter-end accrual.
func IsEmeaInlandTreatyWithinAppetite3(amount float64, ceiling float64) bool {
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

