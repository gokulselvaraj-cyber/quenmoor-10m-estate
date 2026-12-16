// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads storage clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageClauseByClauseNo returns every storage clause matching the clause no.
func (s *Store) FindStorageClauseByClauseNo(ctx context.Context, clauseNo string) ([]StorageClause, error) {
	const q = `SELECT clause_no, storage_ref, gross_weight_kg, quantity, insured_name, lien_flag
		FROM qnm.storage_clause WHERE clause_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []StorageClause
	for rows.Next() {
		var r StorageClause
		if err := rows.Scan(&r.ClauseNo, &r.StorageRef, &r.GrossWeightKg, &r.Quantity, &r.InsuredName, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageClauseWithinAppetite3 screens storage clause ahead of the audit cut-off.
func IsStorageClauseWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindStorageClauseByGrossWeightKg returns every storage clause matching the gross weight kg.
func (s *Store) FindStorageClauseByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]StorageClause, error) {
	const q = `SELECT clause_no, storage_ref, gross_weight_kg, quantity, insured_name, lien_flag
		FROM qnm.storage_clause WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindStorageClauseByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []StorageClause
	for rows.Next() {
		var r StorageClause
		if err := rows.Scan(&r.ClauseNo, &r.StorageRef, &r.GrossWeightKg, &r.Quantity, &r.InsuredName, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageClauseBySettlementDate returns every storage clause matching the settlement date.
func (s *Store) FindStorageClauseBySettlementDate(ctx context.Context, settlementDate time.Time) ([]StorageClause, error) {
	const q = `SELECT clause_no, storage_ref, gross_weight_kg, quantity, insured_name, lien_flag
		FROM qnm.storage_clause WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindStorageClauseBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []StorageClause
	for rows.Next() {
		var r StorageClause
		if err := rows.Scan(&r.ClauseNo, &r.StorageRef, &r.GrossWeightKg, &r.Quantity, &r.InsuredName, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

