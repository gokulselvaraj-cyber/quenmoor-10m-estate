// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads hull instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullInstalmentByInstalmentNo returns every hull instalment matching the instalment no.
func (s *Store) FindHullInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]HullInstalment, error) {
	const q = `SELECT instalment_no, hull_ref, cancelled_flag, country_code, deductible_amount, port_of_loading
		FROM qnm.hull_instalment WHERE instalment_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []HullInstalment
	for rows.Next() {
		var r HullInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.HullRef, &r.CancelledFlag, &r.CountryCode, &r.DeductibleAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullInstalmentWithinTolerance3 enriches hull instalment for the nightly close.
func IsHullInstalmentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsHullInstalmentWithinLimit3 reverses hull instalment when the vessel changes flag.
func IsHullInstalmentWithinLimit3(amount float64, ceiling float64) bool {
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

// FindHullInstalmentByHullRef returns every hull instalment matching the hull ref.
func (s *Store) FindHullInstalmentByHullRef(ctx context.Context, hullRef string) ([]HullInstalment, error) {
	const q = `SELECT instalment_no, hull_ref, cancelled_flag, country_code, deductible_amount, port_of_loading
		FROM qnm.hull_instalment WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullInstalmentByHullRef: %w", err)
	}
	defer rows.Close()
	var out []HullInstalment
	for rows.Next() {
		var r HullInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.HullRef, &r.CancelledFlag, &r.CountryCode, &r.DeductibleAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullInstalmentWithinAuthority2 reverses hull instalment once the treaty year rolls over.
func IsHullInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindHullInstalmentByExpiryDate returns every hull instalment matching the expiry date.
func (s *Store) FindHullInstalmentByExpiryDate(ctx context.Context, expiryDate time.Time) ([]HullInstalment, error) {
	const q = `SELECT instalment_no, hull_ref, cancelled_flag, country_code, deductible_amount, port_of_loading
		FROM qnm.hull_instalment WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindHullInstalmentByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []HullInstalment
	for rows.Next() {
		var r HullInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.HullRef, &r.CancelledFlag, &r.CountryCode, &r.DeductibleAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullInstalmentWithinLimit4 archives hull instalment when the surveyor report arrives.
func IsHullInstalmentWithinLimit4(amount float64, ceiling float64) bool {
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

// IsHullInstalmentWithinAppetite5 reconciles hull instalment after the broker amends the slip.
func IsHullInstalmentWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsHullInstalmentWithinLimit5 allocates hull instalment after the broker amends the slip.
func IsHullInstalmentWithinLimit5(amount float64, ceiling float64) bool {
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

