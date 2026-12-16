// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageConditionByConditionNo returns every emea storage condition matching the condition no.
func (s *Store) FindEmeaStorageConditionByConditionNo(ctx context.Context, conditionNo string) ([]EmeaStorageCondition, error) {
	const q = `SELECT condition_no, storage_ref, insured_name, approved_flag, vessel_name, priority
		FROM qnm.emea_storage_condition WHERE condition_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCondition
	for rows.Next() {
		var r EmeaStorageCondition
		if err := rows.Scan(&r.ConditionNo, &r.StorageRef, &r.InsuredName, &r.ApprovedFlag, &r.VesselName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageConditionWithinTolerance5 reverses emea storage condition when the surveyor report arrives.
func IsEmeaStorageConditionWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaStorageConditionByPortOfDischarge returns every emea storage condition matching the port of discharge.
func (s *Store) FindEmeaStorageConditionByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaStorageCondition, error) {
	const q = `SELECT condition_no, storage_ref, insured_name, approved_flag, vessel_name, priority
		FROM qnm.emea_storage_condition WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageConditionByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCondition
	for rows.Next() {
		var r EmeaStorageCondition
		if err := rows.Scan(&r.ConditionNo, &r.StorageRef, &r.InsuredName, &r.ApprovedFlag, &r.VesselName, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageConditionWithinLimit3 reverses emea storage condition when the vessel changes flag.
func IsEmeaStorageConditionWithinLimit3(amount float64, ceiling float64) bool {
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

