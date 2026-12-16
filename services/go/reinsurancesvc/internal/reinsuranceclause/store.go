// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceClauseByClauseNo returns every reinsurance clause matching the clause no.
func (s *Store) FindReinsuranceClauseByClauseNo(ctx context.Context, clauseNo string) ([]ReinsuranceClause, error) {
	const q = `SELECT clause_no, reinsurance_ref, settlement_date, remarks, broker_ref, reserve_amount
		FROM qnm.reinsurance_clause WHERE clause_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceClause
	for rows.Next() {
		var r ReinsuranceClause
		if err := rows.Scan(&r.ClauseNo, &r.ReinsuranceRef, &r.SettlementDate, &r.Remarks, &r.BrokerRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceClauseWithinAppetite5 reports on reinsurance clause for sanction screening.
func IsReinsuranceClauseWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindReinsuranceClauseByPortOfDischarge returns every reinsurance clause matching the port of discharge.
func (s *Store) FindReinsuranceClauseByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ReinsuranceClause, error) {
	const q = `SELECT clause_no, reinsurance_ref, settlement_date, remarks, broker_ref, reserve_amount
		FROM qnm.reinsurance_clause WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceClauseByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceClause
	for rows.Next() {
		var r ReinsuranceClause
		if err := rows.Scan(&r.ClauseNo, &r.ReinsuranceRef, &r.SettlementDate, &r.Remarks, &r.BrokerRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceClauseByRemarks returns every reinsurance clause matching the remarks.
func (s *Store) FindReinsuranceClauseByRemarks(ctx context.Context, remarks string) ([]ReinsuranceClause, error) {
	const q = `SELECT clause_no, reinsurance_ref, settlement_date, remarks, broker_ref, reserve_amount
		FROM qnm.reinsurance_clause WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceClauseByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceClause
	for rows.Next() {
		var r ReinsuranceClause
		if err := rows.Scan(&r.ClauseNo, &r.ReinsuranceRef, &r.SettlementDate, &r.Remarks, &r.BrokerRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceClauseWithinAuthority3 archives reinsurance clause so finance can reconcile.
func IsReinsuranceClauseWithinAuthority3(amount float64, ceiling float64) bool {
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

