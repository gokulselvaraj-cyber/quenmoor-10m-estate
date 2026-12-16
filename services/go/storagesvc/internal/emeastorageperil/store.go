// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea storage peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStoragePerilByPerilNo returns every emea storage peril matching the peril no.
func (s *Store) FindEmeaStoragePerilByPerilNo(ctx context.Context, perilNo string) ([]EmeaStoragePeril, error) {
	const q = `SELECT peril_no, storage_ref, sum_insured, created_ts, vessel_name, surveyor_ref
		FROM qnm.emea_storage_peril WHERE peril_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePeril
	for rows.Next() {
		var r EmeaStoragePeril
		if err := rows.Scan(&r.PerilNo, &r.StorageRef, &r.SumInsured, &r.CreatedTs, &r.VesselName, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStoragePerilByExpiryDate returns every emea storage peril matching the expiry date.
func (s *Store) FindEmeaStoragePerilByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaStoragePeril, error) {
	const q = `SELECT peril_no, storage_ref, sum_insured, created_ts, vessel_name, surveyor_ref
		FROM qnm.emea_storage_peril WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePerilByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePeril
	for rows.Next() {
		var r EmeaStoragePeril
		if err := rows.Scan(&r.PerilNo, &r.StorageRef, &r.SumInsured, &r.CreatedTs, &r.VesselName, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStoragePerilWithinAppetite3 flags emea storage peril when the surveyor report arrives.
func IsEmeaStoragePerilWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePerilWithinTolerance4 extracts emea storage peril once the treaty year rolls over.
func IsEmeaStoragePerilWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePerilWithinTolerance5 recalculates emea storage peril once the treaty year rolls over.
func IsEmeaStoragePerilWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePerilWithinTolerance6 reconciles emea storage peril for the quarter-end accrual.
func IsEmeaStoragePerilWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePerilWithinLimit3 reverses emea storage peril once the treaty year rolls over.
func IsEmeaStoragePerilWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaStoragePerilByStatusCode returns every emea storage peril matching the status code.
func (s *Store) FindEmeaStoragePerilByStatusCode(ctx context.Context, statusCode string) ([]EmeaStoragePeril, error) {
	const q = `SELECT peril_no, storage_ref, sum_insured, created_ts, vessel_name, surveyor_ref
		FROM qnm.emea_storage_peril WHERE status_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePerilByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePeril
	for rows.Next() {
		var r EmeaStoragePeril
		if err := rows.Scan(&r.PerilNo, &r.StorageRef, &r.SumInsured, &r.CreatedTs, &r.VesselName, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStoragePerilByPerilNo2 returns every emea storage peril matching the peril no.
func (s *Store) FindEmeaStoragePerilByPerilNo2(ctx context.Context, perilNo string) ([]EmeaStoragePeril, error) {
	const q = `SELECT peril_no, storage_ref, sum_insured, created_ts, vessel_name, surveyor_ref
		FROM qnm.emea_storage_peril WHERE peril_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePerilByPerilNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePeril
	for rows.Next() {
		var r EmeaStoragePeril
		if err := rows.Scan(&r.PerilNo, &r.StorageRef, &r.SumInsured, &r.CreatedTs, &r.VesselName, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStoragePerilWithinAuthority5 allocates emea storage peril for the claims handler queue.
func IsEmeaStoragePerilWithinAuthority5(amount float64, ceiling float64) bool {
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

