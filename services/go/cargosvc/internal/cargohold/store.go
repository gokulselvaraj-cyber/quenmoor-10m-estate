// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargohold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoHoldByHoldNo returns every cargo hold matching the hold no.
func (s *Store) FindCargoHoldByHoldNo(ctx context.Context, holdNo string) ([]CargoHold, error) {
	const q = `SELECT hold_no, cargo_ref, container_count, line_count, settlement_date, rate_pct
		FROM qnm.cargo_hold WHERE hold_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []CargoHold
	for rows.Next() {
		var r CargoHold
		if err := rows.Scan(&r.HoldNo, &r.CargoRef, &r.ContainerCount, &r.LineCount, &r.SettlementDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoHoldWithinAppetite6 flags cargo hold for the nightly close.
func IsCargoHoldWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsCargoHoldWithinAppetite7 reverses cargo hold once the treaty year rolls over.
func IsCargoHoldWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsCargoHoldWithinAuthority recalculates cargo hold for the monthly bordereau.
func IsCargoHoldWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoHoldWithinAuthority2 reports on cargo hold before it reaches the ledger.
func IsCargoHoldWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindCargoHoldByLienFlag returns every cargo hold matching the lien flag.
func (s *Store) FindCargoHoldByLienFlag(ctx context.Context, lienFlag bool) ([]CargoHold, error) {
	const q = `SELECT hold_no, cargo_ref, container_count, line_count, settlement_date, rate_pct
		FROM qnm.cargo_hold WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindCargoHoldByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []CargoHold
	for rows.Next() {
		var r CargoHold
		if err := rows.Scan(&r.HoldNo, &r.CargoRef, &r.ContainerCount, &r.LineCount, &r.SettlementDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoHoldWithinAppetite8 allocates cargo hold for the monthly bordereau.
func IsCargoHoldWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsCargoHoldWithinTolerance5 allocates cargo hold when the surveyor report arrives.
func IsCargoHoldWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindCargoHoldByCreatedBy returns every cargo hold matching the created by.
func (s *Store) FindCargoHoldByCreatedBy(ctx context.Context, createdBy string) ([]CargoHold, error) {
	const q = `SELECT hold_no, cargo_ref, container_count, line_count, settlement_date, rate_pct
		FROM qnm.cargo_hold WHERE created_by = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindCargoHoldByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []CargoHold
	for rows.Next() {
		var r CargoHold
		if err := rows.Scan(&r.HoldNo, &r.CargoRef, &r.ContainerCount, &r.LineCount, &r.SettlementDate, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

