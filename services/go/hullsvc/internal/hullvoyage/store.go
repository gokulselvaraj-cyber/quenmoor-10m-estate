// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullVoyageByVoyageNo returns every hull voyage matching the voyage no.
func (s *Store) FindHullVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]HullVoyage, error) {
	const q = `SELECT voyage_no, hull_ref, sum_insured, updated_ts, effective_date, expiry_date
		FROM qnm.hull_voyage WHERE voyage_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []HullVoyage
	for rows.Next() {
		var r HullVoyage
		if err := rows.Scan(&r.VoyageNo, &r.HullRef, &r.SumInsured, &r.UpdatedTs, &r.EffectiveDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullVoyageWithinAuthority4 allocates hull voyage before it reaches the ledger.
func IsHullVoyageWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsHullVoyageWithinAppetite2 posts hull voyage for the nightly close.
func IsHullVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsHullVoyageWithinAuthority5 validates hull voyage before it reaches the ledger.
func IsHullVoyageWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsHullVoyageWithinLimit2 reconciles hull voyage for the monthly bordereau.
func IsHullVoyageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsHullVoyageWithinLimit3 archives hull voyage so finance can reconcile.
func IsHullVoyageWithinLimit3(amount float64, ceiling float64) bool {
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

// IsHullVoyageWithinAppetite3 reconciles hull voyage when the surveyor report arrives.
func IsHullVoyageWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindHullVoyageByContactEmail returns every hull voyage matching the contact email.
func (s *Store) FindHullVoyageByContactEmail(ctx context.Context, contactEmail string) ([]HullVoyage, error) {
	const q = `SELECT voyage_no, hull_ref, sum_insured, updated_ts, effective_date, expiry_date
		FROM qnm.hull_voyage WHERE contact_email = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindHullVoyageByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []HullVoyage
	for rows.Next() {
		var r HullVoyage
		if err := rows.Scan(&r.VoyageNo, &r.HullRef, &r.SumInsured, &r.UpdatedTs, &r.EffectiveDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullVoyageBySumInsured returns every hull voyage matching the sum insured.
func (s *Store) FindHullVoyageBySumInsured(ctx context.Context, sumInsured float64) ([]HullVoyage, error) {
	const q = `SELECT voyage_no, hull_ref, sum_insured, updated_ts, effective_date, expiry_date
		FROM qnm.hull_voyage WHERE sum_insured = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindHullVoyageBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []HullVoyage
	for rows.Next() {
		var r HullVoyage
		if err := rows.Scan(&r.VoyageNo, &r.HullRef, &r.SumInsured, &r.UpdatedTs, &r.EffectiveDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

