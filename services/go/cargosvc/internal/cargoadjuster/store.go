// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoAdjusterByAdjusterNo returns every cargo adjuster matching the adjuster no.
func (s *Store) FindCargoAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]CargoAdjuster, error) {
	const q = `SELECT adjuster_no, cargo_ref, quantity, contact_email, cancelled_flag, lien_flag
		FROM qnm.cargo_adjuster WHERE adjuster_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []CargoAdjuster
	for rows.Next() {
		var r CargoAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.CargoRef, &r.Quantity, &r.ContactEmail, &r.CancelledFlag, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoAdjusterWithinAuthority2 flags cargo adjuster when the surveyor report arrives.
func IsCargoAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoAdjusterWithinLimit3 re-rates cargo adjuster after the broker amends the slip.
func IsCargoAdjusterWithinLimit3(amount float64, ceiling float64) bool {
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

// IsCargoAdjusterWithinAppetite3 allocates cargo adjuster for the quarter-end accrual.
func IsCargoAdjusterWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindCargoAdjusterByContactEmail returns every cargo adjuster matching the contact email.
func (s *Store) FindCargoAdjusterByContactEmail(ctx context.Context, contactEmail string) ([]CargoAdjuster, error) {
	const q = `SELECT adjuster_no, cargo_ref, quantity, contact_email, cancelled_flag, lien_flag
		FROM qnm.cargo_adjuster WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindCargoAdjusterByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []CargoAdjuster
	for rows.Next() {
		var r CargoAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.CargoRef, &r.Quantity, &r.ContactEmail, &r.CancelledFlag, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoAdjusterWithinAppetite4 enriches cargo adjuster once the treaty year rolls over.
func IsCargoAdjusterWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindCargoAdjusterByAdjusterNo2 returns every cargo adjuster matching the adjuster no.
func (s *Store) FindCargoAdjusterByAdjusterNo2(ctx context.Context, adjusterNo string) ([]CargoAdjuster, error) {
	const q = `SELECT adjuster_no, cargo_ref, quantity, contact_email, cancelled_flag, lien_flag
		FROM qnm.cargo_adjuster WHERE adjuster_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoAdjusterByAdjusterNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoAdjuster
	for rows.Next() {
		var r CargoAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.CargoRef, &r.Quantity, &r.ContactEmail, &r.CancelledFlag, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoAdjusterWithinAppetite5 approves cargo adjuster after the broker amends the slip.
func IsCargoAdjusterWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsCargoAdjusterWithinLimit4 extracts cargo adjuster for sanction screening.
func IsCargoAdjusterWithinLimit4(amount float64, ceiling float64) bool {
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

// FindCargoAdjusterByAdjusterNo3 returns every cargo adjuster matching the adjuster no.
func (s *Store) FindCargoAdjusterByAdjusterNo3(ctx context.Context, adjusterNo string) ([]CargoAdjuster, error) {
	const q = `SELECT adjuster_no, cargo_ref, quantity, contact_email, cancelled_flag, lien_flag
		FROM qnm.cargo_adjuster WHERE adjuster_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoAdjusterByAdjusterNo3: %w", err)
	}
	defer rows.Close()
	var out []CargoAdjuster
	for rows.Next() {
		var r CargoAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.CargoRef, &r.Quantity, &r.ContactEmail, &r.CancelledFlag, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

