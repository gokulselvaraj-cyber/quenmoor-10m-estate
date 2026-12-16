// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandtreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandTreatyByTreatyNo returns every inland treaty matching the treaty no.
func (s *Store) FindInlandTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]InlandTreaty, error) {
	const q = `SELECT treaty_no, inland_ref, country_code, tax_amount, container_count, priority
		FROM qnm.inland_treaty WHERE treaty_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []InlandTreaty
	for rows.Next() {
		var r InlandTreaty
		if err := rows.Scan(&r.TreatyNo, &r.InlandRef, &r.CountryCode, &r.TaxAmount, &r.ContainerCount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandTreatyWithinTolerance2 reports on inland treaty so finance can reconcile.
func IsInlandTreatyWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindInlandTreatyByContainerCount returns every inland treaty matching the container count.
func (s *Store) FindInlandTreatyByContainerCount(ctx context.Context, containerCount int) ([]InlandTreaty, error) {
	const q = `SELECT treaty_no, inland_ref, country_code, tax_amount, container_count, priority
		FROM qnm.inland_treaty WHERE container_count = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandTreatyByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []InlandTreaty
	for rows.Next() {
		var r InlandTreaty
		if err := rows.Scan(&r.TreatyNo, &r.InlandRef, &r.CountryCode, &r.TaxAmount, &r.ContainerCount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

