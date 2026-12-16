// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilitypolicy

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac liability policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilityPolicyByPolicyNo returns every apac liability policy matching the policy no.
func (s *Store) FindApacLiabilityPolicyByPolicyNo(ctx context.Context, policyNo string) ([]ApacLiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, rate_pct, updated_ts, settlement_date, port_of_discharge
		FROM qnm.apac_liability_policy WHERE policy_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityPolicy
	for rows.Next() {
		var r ApacLiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.RatePct, &r.UpdatedTs, &r.SettlementDate, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityPolicyByPortOfDischarge returns every apac liability policy matching the port of discharge.
func (s *Store) FindApacLiabilityPolicyByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ApacLiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, rate_pct, updated_ts, settlement_date, port_of_discharge
		FROM qnm.apac_liability_policy WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityPolicyByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityPolicy
	for rows.Next() {
		var r ApacLiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.RatePct, &r.UpdatedTs, &r.SettlementDate, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityPolicyWithinAppetite4 reconciles apac liability policy when the vessel changes flag.
func IsApacLiabilityPolicyWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindApacLiabilityPolicyByRemarks returns every apac liability policy matching the remarks.
func (s *Store) FindApacLiabilityPolicyByRemarks(ctx context.Context, remarks string) ([]ApacLiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, rate_pct, updated_ts, settlement_date, port_of_discharge
		FROM qnm.apac_liability_policy WHERE remarks = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityPolicyByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityPolicy
	for rows.Next() {
		var r ApacLiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.RatePct, &r.UpdatedTs, &r.SettlementDate, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityPolicyByUpdatedTs returns every apac liability policy matching the updated ts.
func (s *Store) FindApacLiabilityPolicyByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]ApacLiabilityPolicy, error) {
	const q = `SELECT policy_no, liability_ref, rate_pct, updated_ts, settlement_date, port_of_discharge
		FROM qnm.apac_liability_policy WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityPolicyByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityPolicy
	for rows.Next() {
		var r ApacLiabilityPolicy
		if err := rows.Scan(&r.PolicyNo, &r.LiabilityRef, &r.RatePct, &r.UpdatedTs, &r.SettlementDate, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

