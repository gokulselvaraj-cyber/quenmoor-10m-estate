// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageClaimByClaimNo returns every storage claim matching the claim no.
func (s *Store) FindStorageClaimByClaimNo(ctx context.Context, claimNo string) ([]StorageClaim, error) {
	const q = `SELECT claim_no, storage_ref, treaty_ref, net_amount, settlement_date, surveyor_ref
		FROM qnm.storage_claim WHERE claim_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []StorageClaim
	for rows.Next() {
		var r StorageClaim
		if err := rows.Scan(&r.ClaimNo, &r.StorageRef, &r.TreatyRef, &r.NetAmount, &r.SettlementDate, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageClaimWithinTolerance3 loads storage claim when the vessel changes flag.
func IsStorageClaimWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsStorageClaimWithinAppetite3 reports on storage claim after the broker amends the slip.
func IsStorageClaimWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsStorageClaimWithinTolerance4 validates storage claim for the nightly close.
func IsStorageClaimWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsStorageClaimWithinLimit3 allocates storage claim ahead of the audit cut-off.
func IsStorageClaimWithinLimit3(amount float64, ceiling float64) bool {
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

// FindStorageClaimByTreatyRef returns every storage claim matching the treaty ref.
func (s *Store) FindStorageClaimByTreatyRef(ctx context.Context, treatyRef string) ([]StorageClaim, error) {
	const q = `SELECT claim_no, storage_ref, treaty_ref, net_amount, settlement_date, surveyor_ref
		FROM qnm.storage_claim WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageClaimByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []StorageClaim
	for rows.Next() {
		var r StorageClaim
		if err := rows.Scan(&r.ClaimNo, &r.StorageRef, &r.TreatyRef, &r.NetAmount, &r.SettlementDate, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageClaimWithinLimit4 reconciles storage claim when the vessel changes flag.
func IsStorageClaimWithinLimit4(amount float64, ceiling float64) bool {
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

