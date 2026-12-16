// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancecarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac reinsurance carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacReinsuranceCarrierByCarrierNo returns every apac reinsurance carrier matching the carrier no.
func (s *Store) FindApacReinsuranceCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]ApacReinsuranceCarrier, error) {
	const q = `SELECT carrier_no, reinsurance_ref, remarks, approved_flag, status_code, peril_code
		FROM qnm.apac_reinsurance_carrier WHERE carrier_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCarrier
	for rows.Next() {
		var r ApacReinsuranceCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ReinsuranceRef, &r.Remarks, &r.ApprovedFlag, &r.StatusCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceCarrierWithinAuthority re-rates apac reinsurance carrier after the broker amends the slip.
func IsApacReinsuranceCarrierWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindApacReinsuranceCarrierByRemarks returns every apac reinsurance carrier matching the remarks.
func (s *Store) FindApacReinsuranceCarrierByRemarks(ctx context.Context, remarks string) ([]ApacReinsuranceCarrier, error) {
	const q = `SELECT carrier_no, reinsurance_ref, remarks, approved_flag, status_code, peril_code
		FROM qnm.apac_reinsurance_carrier WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceCarrierByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCarrier
	for rows.Next() {
		var r ApacReinsuranceCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ReinsuranceRef, &r.Remarks, &r.ApprovedFlag, &r.StatusCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceCarrierWithinTolerance4 extracts apac reinsurance carrier ahead of the audit cut-off.
func IsApacReinsuranceCarrierWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindApacReinsuranceCarrierByApprovedFlag returns every apac reinsurance carrier matching the approved flag.
func (s *Store) FindApacReinsuranceCarrierByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ApacReinsuranceCarrier, error) {
	const q = `SELECT carrier_no, reinsurance_ref, remarks, approved_flag, status_code, peril_code
		FROM qnm.apac_reinsurance_carrier WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceCarrierByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCarrier
	for rows.Next() {
		var r ApacReinsuranceCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ReinsuranceRef, &r.Remarks, &r.ApprovedFlag, &r.StatusCode, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

