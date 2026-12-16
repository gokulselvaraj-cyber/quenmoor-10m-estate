// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancecondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac reinsurance condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacReinsuranceConditionByConditionNo returns every apac reinsurance condition matching the condition no.
func (s *Store) FindApacReinsuranceConditionByConditionNo(ctx context.Context, conditionNo string) ([]ApacReinsuranceCondition, error) {
	const q = `SELECT condition_no, reinsurance_ref, settlement_date, approved_flag, container_count, insured_name
		FROM qnm.apac_reinsurance_condition WHERE condition_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCondition
	for rows.Next() {
		var r ApacReinsuranceCondition
		if err := rows.Scan(&r.ConditionNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.ContainerCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceConditionByExpiryDate returns every apac reinsurance condition matching the expiry date.
func (s *Store) FindApacReinsuranceConditionByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ApacReinsuranceCondition, error) {
	const q = `SELECT condition_no, reinsurance_ref, settlement_date, approved_flag, container_count, insured_name
		FROM qnm.apac_reinsurance_condition WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceConditionByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCondition
	for rows.Next() {
		var r ApacReinsuranceCondition
		if err := rows.Scan(&r.ConditionNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.ContainerCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceConditionByApprovedFlag returns every apac reinsurance condition matching the approved flag.
func (s *Store) FindApacReinsuranceConditionByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ApacReinsuranceCondition, error) {
	const q = `SELECT condition_no, reinsurance_ref, settlement_date, approved_flag, container_count, insured_name
		FROM qnm.apac_reinsurance_condition WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceConditionByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCondition
	for rows.Next() {
		var r ApacReinsuranceCondition
		if err := rows.Scan(&r.ConditionNo, &r.ReinsuranceRef, &r.SettlementDate, &r.ApprovedFlag, &r.ContainerCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceConditionWithinTolerance5 recalculates apac reinsurance condition ahead of the audit cut-off.
func IsApacReinsuranceConditionWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceConditionWithinTolerance6 reports on apac reinsurance condition for the quarter-end accrual.
func IsApacReinsuranceConditionWithinTolerance6(amount float64, ceiling float64) bool {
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

