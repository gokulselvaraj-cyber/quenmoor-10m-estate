// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragerecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac storage recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacStorageRecoveryByRecoveryNo returns every apac storage recovery matching the recovery no.
func (s *Store) FindApacStorageRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]ApacStorageRecovery, error) {
	const q = `SELECT recovery_no, storage_ref, approved_flag, tax_amount, sum_insured, container_count
		FROM qnm.apac_storage_recovery WHERE recovery_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageRecovery
	for rows.Next() {
		var r ApacStorageRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.StorageRef, &r.ApprovedFlag, &r.TaxAmount, &r.SumInsured, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageRecoveryBySurveyorRef returns every apac storage recovery matching the surveyor ref.
func (s *Store) FindApacStorageRecoveryBySurveyorRef(ctx context.Context, surveyorRef string) ([]ApacStorageRecovery, error) {
	const q = `SELECT recovery_no, storage_ref, approved_flag, tax_amount, sum_insured, container_count
		FROM qnm.apac_storage_recovery WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageRecoveryBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageRecovery
	for rows.Next() {
		var r ApacStorageRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.StorageRef, &r.ApprovedFlag, &r.TaxAmount, &r.SumInsured, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageRecoveryBySurveyorRef2 returns every apac storage recovery matching the surveyor ref.
func (s *Store) FindApacStorageRecoveryBySurveyorRef2(ctx context.Context, surveyorRef string) ([]ApacStorageRecovery, error) {
	const q = `SELECT recovery_no, storage_ref, approved_flag, tax_amount, sum_insured, container_count
		FROM qnm.apac_storage_recovery WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageRecoveryBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageRecovery
	for rows.Next() {
		var r ApacStorageRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.StorageRef, &r.ApprovedFlag, &r.TaxAmount, &r.SumInsured, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageRecoveryBySurveyorRef3 returns every apac storage recovery matching the surveyor ref.
func (s *Store) FindApacStorageRecoveryBySurveyorRef3(ctx context.Context, surveyorRef string) ([]ApacStorageRecovery, error) {
	const q = `SELECT recovery_no, storage_ref, approved_flag, tax_amount, sum_insured, container_count
		FROM qnm.apac_storage_recovery WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageRecoveryBySurveyorRef3: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageRecovery
	for rows.Next() {
		var r ApacStorageRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.StorageRef, &r.ApprovedFlag, &r.TaxAmount, &r.SumInsured, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacStorageRecoveryBySurveyorRef4 returns every apac storage recovery matching the surveyor ref.
func (s *Store) FindApacStorageRecoveryBySurveyorRef4(ctx context.Context, surveyorRef string) ([]ApacStorageRecovery, error) {
	const q = `SELECT recovery_no, storage_ref, approved_flag, tax_amount, sum_insured, container_count
		FROM qnm.apac_storage_recovery WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageRecoveryBySurveyorRef4: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageRecovery
	for rows.Next() {
		var r ApacStorageRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.StorageRef, &r.ApprovedFlag, &r.TaxAmount, &r.SumInsured, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacStorageRecoveryWithinAuthority3 validates apac storage recovery for the monthly bordereau.
func IsApacStorageRecoveryWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindApacStorageRecoveryBySurveyorRef5 returns every apac storage recovery matching the surveyor ref.
func (s *Store) FindApacStorageRecoveryBySurveyorRef5(ctx context.Context, surveyorRef string) ([]ApacStorageRecovery, error) {
	const q = `SELECT recovery_no, storage_ref, approved_flag, tax_amount, sum_insured, container_count
		FROM qnm.apac_storage_recovery WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacStorageRecoveryBySurveyorRef5: %w", err)
	}
	defer rows.Close()
	var out []ApacStorageRecovery
	for rows.Next() {
		var r ApacStorageRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.StorageRef, &r.ApprovedFlag, &r.TaxAmount, &r.SumInsured, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

