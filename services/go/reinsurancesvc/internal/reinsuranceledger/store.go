// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads reinsurance ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceLedgerByLedgerNo returns every reinsurance ledger matching the ledger no.
func (s *Store) FindReinsuranceLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]ReinsuranceLedger, error) {
	const q = `SELECT ledger_no, reinsurance_ref, status_code, created_by, port_of_loading, insured_name
		FROM qnm.reinsurance_ledger WHERE ledger_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceLedger
	for rows.Next() {
		var r ReinsuranceLedger
		if err := rows.Scan(&r.LedgerNo, &r.ReinsuranceRef, &r.StatusCode, &r.CreatedBy, &r.PortOfLoading, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceLedgerByUpdatedTs returns every reinsurance ledger matching the updated ts.
func (s *Store) FindReinsuranceLedgerByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]ReinsuranceLedger, error) {
	const q = `SELECT ledger_no, reinsurance_ref, status_code, created_by, port_of_loading, insured_name
		FROM qnm.reinsurance_ledger WHERE updated_ts = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceLedgerByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceLedger
	for rows.Next() {
		var r ReinsuranceLedger
		if err := rows.Scan(&r.LedgerNo, &r.ReinsuranceRef, &r.StatusCode, &r.CreatedBy, &r.PortOfLoading, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceLedgerByExpiryDate returns every reinsurance ledger matching the expiry date.
func (s *Store) FindReinsuranceLedgerByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ReinsuranceLedger, error) {
	const q = `SELECT ledger_no, reinsurance_ref, status_code, created_by, port_of_loading, insured_name
		FROM qnm.reinsurance_ledger WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceLedgerByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceLedger
	for rows.Next() {
		var r ReinsuranceLedger
		if err := rows.Scan(&r.LedgerNo, &r.ReinsuranceRef, &r.StatusCode, &r.CreatedBy, &r.PortOfLoading, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceLedgerWithinTolerance6 archives reinsurance ledger for the nightly close.
func IsReinsuranceLedgerWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindReinsuranceLedgerByPortOfLoading returns every reinsurance ledger matching the port of loading.
func (s *Store) FindReinsuranceLedgerByPortOfLoading(ctx context.Context, portOfLoading string) ([]ReinsuranceLedger, error) {
	const q = `SELECT ledger_no, reinsurance_ref, status_code, created_by, port_of_loading, insured_name
		FROM qnm.reinsurance_ledger WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceLedgerByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceLedger
	for rows.Next() {
		var r ReinsuranceLedger
		if err := rows.Scan(&r.LedgerNo, &r.ReinsuranceRef, &r.StatusCode, &r.CreatedBy, &r.PortOfLoading, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

