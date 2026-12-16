// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea storage exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageExclusionByExclusionNo returns every emea storage exclusion matching the exclusion no.
func (s *Store) FindEmeaStorageExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]EmeaStorageExclusion, error) {
	const q = `SELECT exclusion_no, storage_ref, broker_ref, container_count, surveyor_ref, deductible_amount
		FROM qnm.emea_storage_exclusion WHERE exclusion_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageExclusion
	for rows.Next() {
		var r EmeaStorageExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.StorageRef, &r.BrokerRef, &r.ContainerCount, &r.SurveyorRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageExclusionWithinTolerance3 flags emea storage exclusion before it reaches the ledger.
func IsEmeaStorageExclusionWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageExclusionBySettlementDate returns every emea storage exclusion matching the settlement date.
func (s *Store) FindEmeaStorageExclusionBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaStorageExclusion, error) {
	const q = `SELECT exclusion_no, storage_ref, broker_ref, container_count, surveyor_ref, deductible_amount
		FROM qnm.emea_storage_exclusion WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageExclusionBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageExclusion
	for rows.Next() {
		var r EmeaStorageExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.StorageRef, &r.BrokerRef, &r.ContainerCount, &r.SurveyorRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageExclusionBySurveyorRef returns every emea storage exclusion matching the surveyor ref.
func (s *Store) FindEmeaStorageExclusionBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaStorageExclusion, error) {
	const q = `SELECT exclusion_no, storage_ref, broker_ref, container_count, surveyor_ref, deductible_amount
		FROM qnm.emea_storage_exclusion WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageExclusionBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageExclusion
	for rows.Next() {
		var r EmeaStorageExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.StorageRef, &r.BrokerRef, &r.ContainerCount, &r.SurveyorRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageExclusionWithinTolerance4 reports on emea storage exclusion before it reaches the ledger.
func IsEmeaStorageExclusionWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaStorageExclusionByDeductibleAmount returns every emea storage exclusion matching the deductible amount.
func (s *Store) FindEmeaStorageExclusionByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaStorageExclusion, error) {
	const q = `SELECT exclusion_no, storage_ref, broker_ref, container_count, surveyor_ref, deductible_amount
		FROM qnm.emea_storage_exclusion WHERE deductible_amount = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageExclusionByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageExclusion
	for rows.Next() {
		var r EmeaStorageExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.StorageRef, &r.BrokerRef, &r.ContainerCount, &r.SurveyorRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageExclusionByExclusionNo2 returns every emea storage exclusion matching the exclusion no.
func (s *Store) FindEmeaStorageExclusionByExclusionNo2(ctx context.Context, exclusionNo string) ([]EmeaStorageExclusion, error) {
	const q = `SELECT exclusion_no, storage_ref, broker_ref, container_count, surveyor_ref, deductible_amount
		FROM qnm.emea_storage_exclusion WHERE exclusion_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageExclusionByExclusionNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageExclusion
	for rows.Next() {
		var r EmeaStorageExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.StorageRef, &r.BrokerRef, &r.ContainerCount, &r.SurveyorRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageExclusionByExpiryDate returns every emea storage exclusion matching the expiry date.
func (s *Store) FindEmeaStorageExclusionByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaStorageExclusion, error) {
	const q = `SELECT exclusion_no, storage_ref, broker_ref, container_count, surveyor_ref, deductible_amount
		FROM qnm.emea_storage_exclusion WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageExclusionByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageExclusion
	for rows.Next() {
		var r EmeaStorageExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.StorageRef, &r.BrokerRef, &r.ContainerCount, &r.SurveyorRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageExclusionByStorageRef returns every emea storage exclusion matching the storage ref.
func (s *Store) FindEmeaStorageExclusionByStorageRef(ctx context.Context, storageRef string) ([]EmeaStorageExclusion, error) {
	const q = `SELECT exclusion_no, storage_ref, broker_ref, container_count, surveyor_ref, deductible_amount
		FROM qnm.emea_storage_exclusion WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageExclusionByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageExclusion
	for rows.Next() {
		var r EmeaStorageExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.StorageRef, &r.BrokerRef, &r.ContainerCount, &r.SurveyorRef, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

