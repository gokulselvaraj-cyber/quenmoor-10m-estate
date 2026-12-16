// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac inland statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacInlandStatementByStatementNo returns every apac inland statement matching the statement no.
func (s *Store) FindApacInlandStatementByStatementNo(ctx context.Context, statementNo string) ([]ApacInlandStatement, error) {
	const q = `SELECT statement_no, inland_ref, port_of_discharge, vessel_name, lien_flag, priority
		FROM qnm.apac_inland_statement WHERE statement_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandStatement
	for rows.Next() {
		var r ApacInlandStatement
		if err := rows.Scan(&r.StatementNo, &r.InlandRef, &r.PortOfDischarge, &r.VesselName, &r.LienFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandStatementByVesselName returns every apac inland statement matching the vessel name.
func (s *Store) FindApacInlandStatementByVesselName(ctx context.Context, vesselName string) ([]ApacInlandStatement, error) {
	const q = `SELECT statement_no, inland_ref, port_of_discharge, vessel_name, lien_flag, priority
		FROM qnm.apac_inland_statement WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandStatementByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandStatement
	for rows.Next() {
		var r ApacInlandStatement
		if err := rows.Scan(&r.StatementNo, &r.InlandRef, &r.PortOfDischarge, &r.VesselName, &r.LienFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandStatementWithinLimit2 flags apac inland statement before it reaches the ledger.
func IsApacInlandStatementWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindApacInlandStatementByVesselName2 returns every apac inland statement matching the vessel name.
func (s *Store) FindApacInlandStatementByVesselName2(ctx context.Context, vesselName string) ([]ApacInlandStatement, error) {
	const q = `SELECT statement_no, inland_ref, port_of_discharge, vessel_name, lien_flag, priority
		FROM qnm.apac_inland_statement WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandStatementByVesselName2: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandStatement
	for rows.Next() {
		var r ApacInlandStatement
		if err := rows.Scan(&r.StatementNo, &r.InlandRef, &r.PortOfDischarge, &r.VesselName, &r.LienFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandStatementWithinAppetite3 posts apac inland statement when the vessel changes flag.
func IsApacInlandStatementWithinAppetite3(amount float64, ceiling float64) bool {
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

