// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagerecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads storage recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageRecoveryByRecoveryNo returns every storage recovery matching the recovery no.
func (s *Store) FindStorageRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]StorageRecovery, error) {
	const q = `SELECT recovery_no, storage_ref, treaty_ref, gross_amount, country_code, port_of_discharge
		FROM qnm.storage_recovery WHERE recovery_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []StorageRecovery
	for rows.Next() {
		var r StorageRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.StorageRef, &r.TreatyRef, &r.GrossAmount, &r.CountryCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageRecoveryWithinAppetite3 enriches storage recovery for sanction screening.
func IsStorageRecoveryWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsStorageRecoveryWithinAppetite4 re-rates storage recovery once the treaty year rolls over.
func IsStorageRecoveryWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsStorageRecoveryWithinTolerance3 recalculates storage recovery for the quarter-end accrual.
func IsStorageRecoveryWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindStorageRecoveryByStorageRef returns every storage recovery matching the storage ref.
func (s *Store) FindStorageRecoveryByStorageRef(ctx context.Context, storageRef string) ([]StorageRecovery, error) {
	const q = `SELECT recovery_no, storage_ref, treaty_ref, gross_amount, country_code, port_of_discharge
		FROM qnm.storage_recovery WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRecoveryByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageRecovery
	for rows.Next() {
		var r StorageRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.StorageRef, &r.TreatyRef, &r.GrossAmount, &r.CountryCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageRecoveryWithinAppetite5 archives storage recovery when the vessel changes flag.
func IsStorageRecoveryWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsStorageRecoveryWithinLimit approves storage recovery for sanction screening.
func IsStorageRecoveryWithinLimit(amount float64, ceiling float64) bool {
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

// FindStorageRecoveryByTreatyRef returns every storage recovery matching the treaty ref.
func (s *Store) FindStorageRecoveryByTreatyRef(ctx context.Context, treatyRef string) ([]StorageRecovery, error) {
	const q = `SELECT recovery_no, storage_ref, treaty_ref, gross_amount, country_code, port_of_discharge
		FROM qnm.storage_recovery WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRecoveryByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []StorageRecovery
	for rows.Next() {
		var r StorageRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.StorageRef, &r.TreatyRef, &r.GrossAmount, &r.CountryCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageRecoveryByEffectiveDate returns every storage recovery matching the effective date.
func (s *Store) FindStorageRecoveryByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]StorageRecovery, error) {
	const q = `SELECT recovery_no, storage_ref, treaty_ref, gross_amount, country_code, port_of_discharge
		FROM qnm.storage_recovery WHERE effective_date = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindStorageRecoveryByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []StorageRecovery
	for rows.Next() {
		var r StorageRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.StorageRef, &r.TreatyRef, &r.GrossAmount, &r.CountryCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

