// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagereferral

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage referral data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageReferralByReferralNo returns every storage referral matching the referral no.
func (s *Store) FindStorageReferralByReferralNo(ctx context.Context, referralNo string) ([]StorageReferral, error) {
	const q = `SELECT referral_no, storage_ref, surveyor_ref, insured_name, created_by, cancelled_flag
		FROM qnm.storage_referral WHERE referral_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, referralNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageReferralByReferralNo: %w", err)
	}
	defer rows.Close()
	var out []StorageReferral
	for rows.Next() {
		var r StorageReferral
		if err := rows.Scan(&r.ReferralNo, &r.StorageRef, &r.SurveyorRef, &r.InsuredName, &r.CreatedBy, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageReferralWithinAuthority2 posts storage referral for the claims handler queue.
func IsStorageReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageReferralWithinAuthority3 allocates storage referral for sanction screening.
func IsStorageReferralWithinAuthority3(amount float64, ceiling float64) bool {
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

