// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerStatementByStatementNo returns every emea broker statement matching the statement no.
func (s *Store) FindEmeaBrokerStatementByStatementNo(ctx context.Context, statementNo string) ([]EmeaBrokerStatement, error) {
	const q = `SELECT statement_no, broker_ref, remarks, voyage_ref, quantity, container_count
		FROM qnm.emea_broker_statement WHERE statement_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerStatement
	for rows.Next() {
		var r EmeaBrokerStatement
		if err := rows.Scan(&r.StatementNo, &r.BrokerRef, &r.Remarks, &r.VoyageRef, &r.Quantity, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerStatementByNetAmount returns every emea broker statement matching the net amount.
func (s *Store) FindEmeaBrokerStatementByNetAmount(ctx context.Context, netAmount float64) ([]EmeaBrokerStatement, error) {
	const q = `SELECT statement_no, broker_ref, remarks, voyage_ref, quantity, container_count
		FROM qnm.emea_broker_statement WHERE net_amount = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerStatementByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerStatement
	for rows.Next() {
		var r EmeaBrokerStatement
		if err := rows.Scan(&r.StatementNo, &r.BrokerRef, &r.Remarks, &r.VoyageRef, &r.Quantity, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerStatementWithinAppetite4 loads emea broker statement for the claims handler queue.
func IsEmeaBrokerStatementWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerStatementByVoyageRef returns every emea broker statement matching the voyage ref.
func (s *Store) FindEmeaBrokerStatementByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaBrokerStatement, error) {
	const q = `SELECT statement_no, broker_ref, remarks, voyage_ref, quantity, container_count
		FROM qnm.emea_broker_statement WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerStatementByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerStatement
	for rows.Next() {
		var r EmeaBrokerStatement
		if err := rows.Scan(&r.StatementNo, &r.BrokerRef, &r.Remarks, &r.VoyageRef, &r.Quantity, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerStatementWithinAppetite5 extracts emea broker statement before it reaches the ledger.
func IsEmeaBrokerStatementWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerStatementWithinTolerance2 enriches emea broker statement ahead of the audit cut-off.
func IsEmeaBrokerStatementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerStatementWithinLimit3 extracts emea broker statement when the vessel changes flag.
func IsEmeaBrokerStatementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerStatementWithinAuthority6 posts emea broker statement when the vessel changes flag.
func IsEmeaBrokerStatementWithinAuthority6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaBrokerStatementByStatementNo2 returns every emea broker statement matching the statement no.
func (s *Store) FindEmeaBrokerStatementByStatementNo2(ctx context.Context, statementNo string) ([]EmeaBrokerStatement, error) {
	const q = `SELECT statement_no, broker_ref, remarks, voyage_ref, quantity, container_count
		FROM qnm.emea_broker_statement WHERE statement_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerStatementByStatementNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerStatement
	for rows.Next() {
		var r EmeaBrokerStatement
		if err := rows.Scan(&r.StatementNo, &r.BrokerRef, &r.Remarks, &r.VoyageRef, &r.Quantity, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerStatementByStatementNo3 returns every emea broker statement matching the statement no.
func (s *Store) FindEmeaBrokerStatementByStatementNo3(ctx context.Context, statementNo string) ([]EmeaBrokerStatement, error) {
	const q = `SELECT statement_no, broker_ref, remarks, voyage_ref, quantity, container_count
		FROM qnm.emea_broker_statement WHERE statement_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerStatementByStatementNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerStatement
	for rows.Next() {
		var r EmeaBrokerStatement
		if err := rows.Scan(&r.StatementNo, &r.BrokerRef, &r.Remarks, &r.VoyageRef, &r.Quantity, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

