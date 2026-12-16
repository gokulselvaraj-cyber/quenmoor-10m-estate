// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagepolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStoragePolicyByPolicyNo returns every storage policy matching the policy no.
func (s *Store) FindStoragePolicyByPolicyNo(ctx context.Context, policyNo string) ([]StoragePolicy, error) {
	const q = `SELECT policy_no, storage_ref, settlement_date, vessel_name, status_code, approved_flag
		FROM qnm.storage_policy WHERE policy_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []StoragePolicy
	for rows.Next() {
		var r StoragePolicy
		if err := rows.Scan(&r.PolicyNo, &r.StorageRef, &r.SettlementDate, &r.VesselName, &r.StatusCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStoragePolicyWithinLimit archives storage policy when the vessel changes flag.
func IsStoragePolicyWithinLimit(amount float64, ceiling float64) bool {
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

// IsStoragePolicyWithinTolerance4 loads storage policy so finance can reconcile.
func IsStoragePolicyWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindStoragePolicyByApprovedFlag returns every storage policy matching the approved flag.
func (s *Store) FindStoragePolicyByApprovedFlag(ctx context.Context, approvedFlag bool) ([]StoragePolicy, error) {
	const q = `SELECT policy_no, storage_ref, settlement_date, vessel_name, status_code, approved_flag
		FROM qnm.storage_policy WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePolicyByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []StoragePolicy
	for rows.Next() {
		var r StoragePolicy
		if err := rows.Scan(&r.PolicyNo, &r.StorageRef, &r.SettlementDate, &r.VesselName, &r.StatusCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStoragePolicyByStatusCode returns every storage policy matching the status code.
func (s *Store) FindStoragePolicyByStatusCode(ctx context.Context, statusCode string) ([]StoragePolicy, error) {
	const q = `SELECT policy_no, storage_ref, settlement_date, vessel_name, status_code, approved_flag
		FROM qnm.storage_policy WHERE status_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePolicyByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []StoragePolicy
	for rows.Next() {
		var r StoragePolicy
		if err := rows.Scan(&r.PolicyNo, &r.StorageRef, &r.SettlementDate, &r.VesselName, &r.StatusCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStoragePolicyByInsuredName returns every storage policy matching the insured name.
func (s *Store) FindStoragePolicyByInsuredName(ctx context.Context, insuredName string) ([]StoragePolicy, error) {
	const q = `SELECT policy_no, storage_ref, settlement_date, vessel_name, status_code, approved_flag
		FROM qnm.storage_policy WHERE insured_name = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindStoragePolicyByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []StoragePolicy
	for rows.Next() {
		var r StoragePolicy
		if err := rows.Scan(&r.PolicyNo, &r.StorageRef, &r.SettlementDate, &r.VesselName, &r.StatusCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStoragePolicyWithinTolerance5 validates storage policy for the quarter-end accrual.
func IsStoragePolicyWithinTolerance5(amount float64, ceiling float64) bool {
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

