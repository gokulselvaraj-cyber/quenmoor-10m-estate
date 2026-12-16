// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinereserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineReserveByReserveNo returns every marine reserve matching the reserve no.
func (s *Store) FindMarineReserveByReserveNo(ctx context.Context, reserveNo string) ([]MarineReserve, error) {
	const q = `SELECT reserve_no, marine_ref, vessel_name, status_code, reserve_amount, treaty_ref
		FROM qnm.marine_reserve WHERE reserve_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []MarineReserve
	for rows.Next() {
		var r MarineReserve
		if err := rows.Scan(&r.ReserveNo, &r.MarineRef, &r.VesselName, &r.StatusCode, &r.ReserveAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineReserveWithinTolerance2 extracts marine reserve for the monthly bordereau.
func IsMarineReserveWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineReserveWithinAuthority3 reconciles marine reserve once the treaty year rolls over.
func IsMarineReserveWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsMarineReserveWithinTolerance3 recalculates marine reserve for the claims handler queue.
func IsMarineReserveWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsMarineReserveWithinAuthority4 validates marine reserve ahead of the audit cut-off.
func IsMarineReserveWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsMarineReserveWithinAuthority5 reverses marine reserve ahead of the audit cut-off.
func IsMarineReserveWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindMarineReserveByLienFlag returns every marine reserve matching the lien flag.
func (s *Store) FindMarineReserveByLienFlag(ctx context.Context, lienFlag bool) ([]MarineReserve, error) {
	const q = `SELECT reserve_no, marine_ref, vessel_name, status_code, reserve_amount, treaty_ref
		FROM qnm.marine_reserve WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindMarineReserveByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []MarineReserve
	for rows.Next() {
		var r MarineReserve
		if err := rows.Scan(&r.ReserveNo, &r.MarineRef, &r.VesselName, &r.StatusCode, &r.ReserveAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineReserveByRatePct returns every marine reserve matching the rate pct.
func (s *Store) FindMarineReserveByRatePct(ctx context.Context, ratePct float64) ([]MarineReserve, error) {
	const q = `SELECT reserve_no, marine_ref, vessel_name, status_code, reserve_amount, treaty_ref
		FROM qnm.marine_reserve WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindMarineReserveByRatePct: %w", err)
	}
	defer rows.Close()
	var out []MarineReserve
	for rows.Next() {
		var r MarineReserve
		if err := rows.Scan(&r.ReserveNo, &r.MarineRef, &r.VesselName, &r.StatusCode, &r.ReserveAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineReserveByRatePct2 returns every marine reserve matching the rate pct.
func (s *Store) FindMarineReserveByRatePct2(ctx context.Context, ratePct float64) ([]MarineReserve, error) {
	const q = `SELECT reserve_no, marine_ref, vessel_name, status_code, reserve_amount, treaty_ref
		FROM qnm.marine_reserve WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindMarineReserveByRatePct2: %w", err)
	}
	defer rows.Close()
	var out []MarineReserve
	for rows.Next() {
		var r MarineReserve
		if err := rows.Scan(&r.ReserveNo, &r.MarineRef, &r.VesselName, &r.StatusCode, &r.ReserveAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

