// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargolineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoLineslipByLineslipNo returns every cargo lineslip matching the lineslip no.
func (s *Store) FindCargoLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]CargoLineslip, error) {
	const q = `SELECT lineslip_no, cargo_ref, net_amount, quantity, gross_amount, created_by
		FROM qnm.cargo_lineslip WHERE lineslip_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []CargoLineslip
	for rows.Next() {
		var r CargoLineslip
		if err := rows.Scan(&r.LineslipNo, &r.CargoRef, &r.NetAmount, &r.Quantity, &r.GrossAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoLineslipWithinAppetite3 reverses cargo lineslip for the claims handler queue.
func IsCargoLineslipWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsCargoLineslipWithinLimit reconciles cargo lineslip when the surveyor report arrives.
func IsCargoLineslipWithinLimit(amount float64, ceiling float64) bool {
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

// FindCargoLineslipByTreatyRef returns every cargo lineslip matching the treaty ref.
func (s *Store) FindCargoLineslipByTreatyRef(ctx context.Context, treatyRef string) ([]CargoLineslip, error) {
	const q = `SELECT lineslip_no, cargo_ref, net_amount, quantity, gross_amount, created_by
		FROM qnm.cargo_lineslip WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoLineslipByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []CargoLineslip
	for rows.Next() {
		var r CargoLineslip
		if err := rows.Scan(&r.LineslipNo, &r.CargoRef, &r.NetAmount, &r.Quantity, &r.GrossAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoLineslipWithinLimit2 flags cargo lineslip before it reaches the ledger.
func IsCargoLineslipWithinLimit2(amount float64, ceiling float64) bool {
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

