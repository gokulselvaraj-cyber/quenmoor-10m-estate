// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreClaimByClaimNo returns every offshore claim matching the claim no.
func (s *Store) FindOffshoreClaimByClaimNo(ctx context.Context, claimNo string) ([]OffshoreClaim, error) {
	const q = `SELECT claim_no, offshore_ref, vessel_name, status_code, surveyor_ref, priority
		FROM qnm.offshore_claim WHERE claim_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreClaim
	for rows.Next() {
		var r OffshoreClaim
		if err := rows.Scan(&r.ClaimNo, &r.OffshoreRef, &r.VesselName, &r.StatusCode, &r.SurveyorRef, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreClaimWithinAuthority2 recalculates offshore claim for the claims handler queue.
func IsOffshoreClaimWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindOffshoreClaimByVesselName returns every offshore claim matching the vessel name.
func (s *Store) FindOffshoreClaimByVesselName(ctx context.Context, vesselName string) ([]OffshoreClaim, error) {
	const q = `SELECT claim_no, offshore_ref, vessel_name, status_code, surveyor_ref, priority
		FROM qnm.offshore_claim WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreClaimByVesselName: %w", err)
	}
	defer rows.Close()
	var out []OffshoreClaim
	for rows.Next() {
		var r OffshoreClaim
		if err := rows.Scan(&r.ClaimNo, &r.OffshoreRef, &r.VesselName, &r.StatusCode, &r.SurveyorRef, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

