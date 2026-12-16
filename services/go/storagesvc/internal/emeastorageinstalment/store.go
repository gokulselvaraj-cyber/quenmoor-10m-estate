// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageInstalmentByInstalmentNo returns every emea storage instalment matching the instalment no.
func (s *Store) FindEmeaStorageInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]EmeaStorageInstalment, error) {
	const q = `SELECT instalment_no, storage_ref, cancelled_flag, sum_insured, priority, vessel_name
		FROM qnm.emea_storage_instalment WHERE instalment_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInstalment
	for rows.Next() {
		var r EmeaStorageInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.StorageRef, &r.CancelledFlag, &r.SumInsured, &r.Priority, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageInstalmentByCancelledFlag returns every emea storage instalment matching the cancelled flag.
func (s *Store) FindEmeaStorageInstalmentByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaStorageInstalment, error) {
	const q = `SELECT instalment_no, storage_ref, cancelled_flag, sum_insured, priority, vessel_name
		FROM qnm.emea_storage_instalment WHERE cancelled_flag = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInstalmentByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInstalment
	for rows.Next() {
		var r EmeaStorageInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.StorageRef, &r.CancelledFlag, &r.SumInsured, &r.Priority, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageInstalmentWithinAuthority3 posts emea storage instalment for the nightly close.
func IsEmeaStorageInstalmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageInstalmentByStorageRef returns every emea storage instalment matching the storage ref.
func (s *Store) FindEmeaStorageInstalmentByStorageRef(ctx context.Context, storageRef string) ([]EmeaStorageInstalment, error) {
	const q = `SELECT instalment_no, storage_ref, cancelled_flag, sum_insured, priority, vessel_name
		FROM qnm.emea_storage_instalment WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageInstalmentByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageInstalment
	for rows.Next() {
		var r EmeaStorageInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.StorageRef, &r.CancelledFlag, &r.SumInsured, &r.Priority, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageInstalmentWithinAppetite3 allocates emea storage instalment when the surveyor report arrives.
func IsEmeaStorageInstalmentWithinAppetite3(amount float64, ceiling float64) bool {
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

