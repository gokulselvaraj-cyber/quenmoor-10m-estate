// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargoclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac cargo claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacCargoClaimByClaimNo returns every apac cargo claim matching the claim no.
func (s *Store) FindApacCargoClaimByClaimNo(ctx context.Context, claimNo string) ([]ApacCargoClaim, error) {
	const q = `SELECT claim_no, cargo_ref, treaty_ref, port_of_discharge, lien_flag, status_code
		FROM qnm.apac_cargo_claim WHERE claim_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoClaim
	for rows.Next() {
		var r ApacCargoClaim
		if err := rows.Scan(&r.ClaimNo, &r.CargoRef, &r.TreatyRef, &r.PortOfDischarge, &r.LienFlag, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoClaimWithinAuthority4 loads apac cargo claim for the quarter-end accrual.
func IsApacCargoClaimWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindApacCargoClaimByClaimNo2 returns every apac cargo claim matching the claim no.
func (s *Store) FindApacCargoClaimByClaimNo2(ctx context.Context, claimNo string) ([]ApacCargoClaim, error) {
	const q = `SELECT claim_no, cargo_ref, treaty_ref, port_of_discharge, lien_flag, status_code
		FROM qnm.apac_cargo_claim WHERE claim_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoClaimByClaimNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoClaim
	for rows.Next() {
		var r ApacCargoClaim
		if err := rows.Scan(&r.ClaimNo, &r.CargoRef, &r.TreatyRef, &r.PortOfDischarge, &r.LienFlag, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoClaimWithinAppetite reconciles apac cargo claim for the quarter-end accrual.
func IsApacCargoClaimWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacCargoClaimWithinLimit4 screens apac cargo claim for the monthly bordereau.
func IsApacCargoClaimWithinLimit4(amount float64, ceiling float64) bool {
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

// FindApacCargoClaimByQuantity returns every apac cargo claim matching the quantity.
func (s *Store) FindApacCargoClaimByQuantity(ctx context.Context, quantity int) ([]ApacCargoClaim, error) {
	const q = `SELECT claim_no, cargo_ref, treaty_ref, port_of_discharge, lien_flag, status_code
		FROM qnm.apac_cargo_claim WHERE quantity = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoClaimByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoClaim
	for rows.Next() {
		var r ApacCargoClaim
		if err := rows.Scan(&r.ClaimNo, &r.CargoRef, &r.TreatyRef, &r.PortOfDischarge, &r.LienFlag, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

