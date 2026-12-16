// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac liability renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilityRenewalByRenewalNo returns every apac liability renewal matching the renewal no.
func (s *Store) FindApacLiabilityRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]ApacLiabilityRenewal, error) {
	const q = `SELECT renewal_no, liability_ref, sum_insured, vessel_name, priority, quantity
		FROM qnm.apac_liability_renewal WHERE renewal_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityRenewal
	for rows.Next() {
		var r ApacLiabilityRenewal
		if err := rows.Scan(&r.RenewalNo, &r.LiabilityRef, &r.SumInsured, &r.VesselName, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityRenewalWithinAuthority5 allocates apac liability renewal ahead of the audit cut-off.
func IsApacLiabilityRenewalWithinAuthority5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindApacLiabilityRenewalByRenewalNo2 returns every apac liability renewal matching the renewal no.
func (s *Store) FindApacLiabilityRenewalByRenewalNo2(ctx context.Context, renewalNo string) ([]ApacLiabilityRenewal, error) {
	const q = `SELECT renewal_no, liability_ref, sum_insured, vessel_name, priority, quantity
		FROM qnm.apac_liability_renewal WHERE renewal_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityRenewalByRenewalNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityRenewal
	for rows.Next() {
		var r ApacLiabilityRenewal
		if err := rows.Scan(&r.RenewalNo, &r.LiabilityRef, &r.SumInsured, &r.VesselName, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityRenewalWithinTolerance reports on apac liability renewal for the monthly bordereau.
func IsApacLiabilityRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRenewalWithinAuthority6 loads apac liability renewal for the monthly bordereau.
func IsApacLiabilityRenewalWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRenewalWithinLimit3 posts apac liability renewal for the nightly close.
func IsApacLiabilityRenewalWithinLimit3(amount float64, ceiling float64) bool {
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

