// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceClauseByClauseNo returns every emea reinsurance clause matching the clause no.
func (s *Store) FindEmeaReinsuranceClauseByClauseNo(ctx context.Context, clauseNo string) ([]EmeaReinsuranceClause, error) {
	const q = `SELECT clause_no, reinsurance_ref, gross_amount, remarks, peril_code, settlement_date
		FROM qnm.emea_reinsurance_clause WHERE clause_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceClause
	for rows.Next() {
		var r EmeaReinsuranceClause
		if err := rows.Scan(&r.ClauseNo, &r.ReinsuranceRef, &r.GrossAmount, &r.Remarks, &r.PerilCode, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceClauseWithinLimit2 flags emea reinsurance clause ahead of the audit cut-off.
func IsEmeaReinsuranceClauseWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceClauseByLienFlag returns every emea reinsurance clause matching the lien flag.
func (s *Store) FindEmeaReinsuranceClauseByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaReinsuranceClause, error) {
	const q = `SELECT clause_no, reinsurance_ref, gross_amount, remarks, peril_code, settlement_date
		FROM qnm.emea_reinsurance_clause WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceClauseByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceClause
	for rows.Next() {
		var r EmeaReinsuranceClause
		if err := rows.Scan(&r.ClauseNo, &r.ReinsuranceRef, &r.GrossAmount, &r.Remarks, &r.PerilCode, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

