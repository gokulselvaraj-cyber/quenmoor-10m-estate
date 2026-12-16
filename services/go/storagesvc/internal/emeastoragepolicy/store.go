// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragepolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStoragePolicyByPolicyNo returns every emea storage policy matching the policy no.
func (s *Store) FindEmeaStoragePolicyByPolicyNo(ctx context.Context, policyNo string) ([]EmeaStoragePolicy, error) {
	const q = `SELECT policy_no, storage_ref, treaty_ref, sum_insured, port_of_discharge, status_code
		FROM qnm.emea_storage_policy WHERE policy_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePolicy
	for rows.Next() {
		var r EmeaStoragePolicy
		if err := rows.Scan(&r.PolicyNo, &r.StorageRef, &r.TreatyRef, &r.SumInsured, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStoragePolicyByPerilCode returns every emea storage policy matching the peril code.
func (s *Store) FindEmeaStoragePolicyByPerilCode(ctx context.Context, perilCode string) ([]EmeaStoragePolicy, error) {
	const q = `SELECT policy_no, storage_ref, treaty_ref, sum_insured, port_of_discharge, status_code
		FROM qnm.emea_storage_policy WHERE peril_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePolicyByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePolicy
	for rows.Next() {
		var r EmeaStoragePolicy
		if err := rows.Scan(&r.PolicyNo, &r.StorageRef, &r.TreatyRef, &r.SumInsured, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStoragePolicyByStorageRef returns every emea storage policy matching the storage ref.
func (s *Store) FindEmeaStoragePolicyByStorageRef(ctx context.Context, storageRef string) ([]EmeaStoragePolicy, error) {
	const q = `SELECT policy_no, storage_ref, treaty_ref, sum_insured, port_of_discharge, status_code
		FROM qnm.emea_storage_policy WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePolicyByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePolicy
	for rows.Next() {
		var r EmeaStoragePolicy
		if err := rows.Scan(&r.PolicyNo, &r.StorageRef, &r.TreatyRef, &r.SumInsured, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStoragePolicyWithinAuthority2 loads emea storage policy for sanction screening.
func IsEmeaStoragePolicyWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaStoragePolicyByPerilCode2 returns every emea storage policy matching the peril code.
func (s *Store) FindEmeaStoragePolicyByPerilCode2(ctx context.Context, perilCode string) ([]EmeaStoragePolicy, error) {
	const q = `SELECT policy_no, storage_ref, treaty_ref, sum_insured, port_of_discharge, status_code
		FROM qnm.emea_storage_policy WHERE peril_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePolicyByPerilCode2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePolicy
	for rows.Next() {
		var r EmeaStoragePolicy
		if err := rows.Scan(&r.PolicyNo, &r.StorageRef, &r.TreatyRef, &r.SumInsured, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStoragePolicyByStorageRef2 returns every emea storage policy matching the storage ref.
func (s *Store) FindEmeaStoragePolicyByStorageRef2(ctx context.Context, storageRef string) ([]EmeaStoragePolicy, error) {
	const q = `SELECT policy_no, storage_ref, treaty_ref, sum_insured, port_of_discharge, status_code
		FROM qnm.emea_storage_policy WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePolicyByStorageRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePolicy
	for rows.Next() {
		var r EmeaStoragePolicy
		if err := rows.Scan(&r.PolicyNo, &r.StorageRef, &r.TreatyRef, &r.SumInsured, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStoragePolicyBySumInsured returns every emea storage policy matching the sum insured.
func (s *Store) FindEmeaStoragePolicyBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaStoragePolicy, error) {
	const q = `SELECT policy_no, storage_ref, treaty_ref, sum_insured, port_of_discharge, status_code
		FROM qnm.emea_storage_policy WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePolicyBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePolicy
	for rows.Next() {
		var r EmeaStoragePolicy
		if err := rows.Scan(&r.PolicyNo, &r.StorageRef, &r.TreatyRef, &r.SumInsured, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

