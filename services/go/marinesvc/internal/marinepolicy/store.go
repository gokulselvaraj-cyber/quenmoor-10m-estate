// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinepolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarinePolicyByPolicyNo returns every marine policy matching the policy no.
func (s *Store) FindMarinePolicyByPolicyNo(ctx context.Context, policyNo string) ([]MarinePolicy, error) {
	const q = `SELECT policy_no, marine_ref, insured_name, vessel_name, port_of_loading, net_amount
		FROM qnm.marine_policy WHERE policy_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []MarinePolicy
	for rows.Next() {
		var r MarinePolicy
		if err := rows.Scan(&r.PolicyNo, &r.MarineRef, &r.InsuredName, &r.VesselName, &r.PortOfLoading, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarinePolicyWithinLimit4 screens marine policy for sanction screening.
func IsMarinePolicyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsMarinePolicyWithinTolerance2 extracts marine policy once the treaty year rolls over.
func IsMarinePolicyWithinTolerance2(amount float64, ceiling float64) bool {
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

