// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityClaimByClaimNo returns every emea liability claim matching the claim no.
func (s *Store) FindEmeaLiabilityClaimByClaimNo(ctx context.Context, claimNo string) ([]EmeaLiabilityClaim, error) {
	const q = `SELECT claim_no, liability_ref, reserve_amount, peril_code, created_by, broker_ref
		FROM qnm.emea_liability_claim WHERE claim_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityClaim
	for rows.Next() {
		var r EmeaLiabilityClaim
		if err := rows.Scan(&r.ClaimNo, &r.LiabilityRef, &r.ReserveAmount, &r.PerilCode, &r.CreatedBy, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityClaimWithinAuthority3 allocates emea liability claim for the nightly close.
func IsEmeaLiabilityClaimWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityClaimWithinAuthority4 enriches emea liability claim when the surveyor report arrives.
func IsEmeaLiabilityClaimWithinAuthority4(amount float64, ceiling float64) bool {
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

