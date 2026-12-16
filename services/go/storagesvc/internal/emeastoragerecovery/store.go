// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragerecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageRecoveryByRecoveryNo returns every emea storage recovery matching the recovery no.
func (s *Store) FindEmeaStorageRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]EmeaStorageRecovery, error) {
	const q = `SELECT recovery_no, storage_ref, peril_code, approved_flag, surveyor_ref, sum_insured
		FROM qnm.emea_storage_recovery WHERE recovery_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageRecovery
	for rows.Next() {
		var r EmeaStorageRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.StorageRef, &r.PerilCode, &r.ApprovedFlag, &r.SurveyorRef, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageRecoveryWithinTolerance loads emea storage recovery for the claims handler queue.
func IsEmeaStorageRecoveryWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRecoveryWithinLimit3 recalculates emea storage recovery before it reaches the ledger.
func IsEmeaStorageRecoveryWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRecoveryWithinLimit4 allocates emea storage recovery when the surveyor report arrives.
func IsEmeaStorageRecoveryWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageRecoveryWithinTolerance2 enriches emea storage recovery for the monthly bordereau.
func IsEmeaStorageRecoveryWithinTolerance2(amount float64, ceiling float64) bool {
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

