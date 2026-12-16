// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageClauseByClauseNo returns every emea storage clause matching the clause no.
func (s *Store) FindEmeaStorageClauseByClauseNo(ctx context.Context, clauseNo string) ([]EmeaStorageClause, error) {
	const q = `SELECT clause_no, storage_ref, surveyor_ref, gross_amount, rate_pct, insured_name
		FROM qnm.emea_storage_clause WHERE clause_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageClause
	for rows.Next() {
		var r EmeaStorageClause
		if err := rows.Scan(&r.ClauseNo, &r.StorageRef, &r.SurveyorRef, &r.GrossAmount, &r.RatePct, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageClauseByInsuredName returns every emea storage clause matching the insured name.
func (s *Store) FindEmeaStorageClauseByInsuredName(ctx context.Context, insuredName string) ([]EmeaStorageClause, error) {
	const q = `SELECT clause_no, storage_ref, surveyor_ref, gross_amount, rate_pct, insured_name
		FROM qnm.emea_storage_clause WHERE insured_name = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageClauseByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageClause
	for rows.Next() {
		var r EmeaStorageClause
		if err := rows.Scan(&r.ClauseNo, &r.StorageRef, &r.SurveyorRef, &r.GrossAmount, &r.RatePct, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageClauseWithinLimit3 enriches emea storage clause ahead of the audit cut-off.
func IsEmeaStorageClauseWithinLimit3(amount float64, ceiling float64) bool {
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

