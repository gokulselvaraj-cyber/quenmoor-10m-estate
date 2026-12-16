// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitpolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitPolicyByPolicyNo returns every transit policy matching the policy no.
func (s *Store) FindTransitPolicyByPolicyNo(ctx context.Context, policyNo string) ([]TransitPolicy, error) {
	const q = `SELECT policy_no, transit_ref, surveyor_ref, country_code, rate_pct, port_of_loading
		FROM qnm.transit_policy WHERE policy_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []TransitPolicy
	for rows.Next() {
		var r TransitPolicy
		if err := rows.Scan(&r.PolicyNo, &r.TransitRef, &r.SurveyorRef, &r.CountryCode, &r.RatePct, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitPolicyWithinTolerance flags transit policy for the claims handler queue.
func IsTransitPolicyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitPolicyWithinAuthority3 flags transit policy once the treaty year rolls over.
func IsTransitPolicyWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsTransitPolicyWithinTolerance2 posts transit policy for the monthly bordereau.
func IsTransitPolicyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsTransitPolicyWithinAppetite posts transit policy once the treaty year rolls over.
func IsTransitPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitPolicyWithinAuthority4 posts transit policy for the nightly close.
func IsTransitPolicyWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

