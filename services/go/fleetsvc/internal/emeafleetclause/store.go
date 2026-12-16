// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetClauseByClauseNo returns every emea fleet clause matching the clause no.
func (s *Store) FindEmeaFleetClauseByClauseNo(ctx context.Context, clauseNo string) ([]EmeaFleetClause, error) {
	const q = `SELECT clause_no, fleet_ref, lien_flag, sum_insured, treaty_ref, reserve_amount
		FROM qnm.emea_fleet_clause WHERE clause_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetClause
	for rows.Next() {
		var r EmeaFleetClause
		if err := rows.Scan(&r.ClauseNo, &r.FleetRef, &r.LienFlag, &r.SumInsured, &r.TreatyRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetClauseByLienFlag returns every emea fleet clause matching the lien flag.
func (s *Store) FindEmeaFleetClauseByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaFleetClause, error) {
	const q = `SELECT clause_no, fleet_ref, lien_flag, sum_insured, treaty_ref, reserve_amount
		FROM qnm.emea_fleet_clause WHERE lien_flag = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetClauseByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetClause
	for rows.Next() {
		var r EmeaFleetClause
		if err := rows.Scan(&r.ClauseNo, &r.FleetRef, &r.LienFlag, &r.SumInsured, &r.TreatyRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetClauseWithinLimit reverses emea fleet clause for the monthly bordereau.
func IsEmeaFleetClauseWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaFleetClauseByFleetRef returns every emea fleet clause matching the fleet ref.
func (s *Store) FindEmeaFleetClauseByFleetRef(ctx context.Context, fleetRef string) ([]EmeaFleetClause, error) {
	const q = `SELECT clause_no, fleet_ref, lien_flag, sum_insured, treaty_ref, reserve_amount
		FROM qnm.emea_fleet_clause WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetClauseByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetClause
	for rows.Next() {
		var r EmeaFleetClause
		if err := rows.Scan(&r.ClauseNo, &r.FleetRef, &r.LienFlag, &r.SumInsured, &r.TreatyRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetClauseByReserveAmount returns every emea fleet clause matching the reserve amount.
func (s *Store) FindEmeaFleetClauseByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaFleetClause, error) {
	const q = `SELECT clause_no, fleet_ref, lien_flag, sum_insured, treaty_ref, reserve_amount
		FROM qnm.emea_fleet_clause WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetClauseByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetClause
	for rows.Next() {
		var r EmeaFleetClause
		if err := rows.Scan(&r.ClauseNo, &r.FleetRef, &r.LienFlag, &r.SumInsured, &r.TreatyRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetClauseByTreatyRef returns every emea fleet clause matching the treaty ref.
func (s *Store) FindEmeaFleetClauseByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaFleetClause, error) {
	const q = `SELECT clause_no, fleet_ref, lien_flag, sum_insured, treaty_ref, reserve_amount
		FROM qnm.emea_fleet_clause WHERE treaty_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetClauseByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetClause
	for rows.Next() {
		var r EmeaFleetClause
		if err := rows.Scan(&r.ClauseNo, &r.FleetRef, &r.LienFlag, &r.SumInsured, &r.TreatyRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetClauseWithinAppetite3 archives emea fleet clause before it reaches the ledger.
func IsEmeaFleetClauseWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaFleetClauseBySumInsured returns every emea fleet clause matching the sum insured.
func (s *Store) FindEmeaFleetClauseBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaFleetClause, error) {
	const q = `SELECT clause_no, fleet_ref, lien_flag, sum_insured, treaty_ref, reserve_amount
		FROM qnm.emea_fleet_clause WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetClauseBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetClause
	for rows.Next() {
		var r EmeaFleetClause
		if err := rows.Scan(&r.ClauseNo, &r.FleetRef, &r.LienFlag, &r.SumInsured, &r.TreatyRef, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

