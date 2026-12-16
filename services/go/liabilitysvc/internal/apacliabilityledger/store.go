// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac liability ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilityLedgerByLedgerNo returns every apac liability ledger matching the ledger no.
func (s *Store) FindApacLiabilityLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]ApacLiabilityLedger, error) {
	const q = `SELECT ledger_no, liability_ref, insured_name, contact_email, updated_ts, broker_ref
		FROM qnm.apac_liability_ledger WHERE ledger_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityLedger
	for rows.Next() {
		var r ApacLiabilityLedger
		if err := rows.Scan(&r.LedgerNo, &r.LiabilityRef, &r.InsuredName, &r.ContactEmail, &r.UpdatedTs, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityLedgerByUpdatedTs returns every apac liability ledger matching the updated ts.
func (s *Store) FindApacLiabilityLedgerByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]ApacLiabilityLedger, error) {
	const q = `SELECT ledger_no, liability_ref, insured_name, contact_email, updated_ts, broker_ref
		FROM qnm.apac_liability_ledger WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityLedgerByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityLedger
	for rows.Next() {
		var r ApacLiabilityLedger
		if err := rows.Scan(&r.LedgerNo, &r.LiabilityRef, &r.InsuredName, &r.ContactEmail, &r.UpdatedTs, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityLedgerByLiabilityRef returns every apac liability ledger matching the liability ref.
func (s *Store) FindApacLiabilityLedgerByLiabilityRef(ctx context.Context, liabilityRef string) ([]ApacLiabilityLedger, error) {
	const q = `SELECT ledger_no, liability_ref, insured_name, contact_email, updated_ts, broker_ref
		FROM qnm.apac_liability_ledger WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityLedgerByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityLedger
	for rows.Next() {
		var r ApacLiabilityLedger
		if err := rows.Scan(&r.LedgerNo, &r.LiabilityRef, &r.InsuredName, &r.ContactEmail, &r.UpdatedTs, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityLedgerWithinTolerance extracts apac liability ledger for the monthly bordereau.
func IsApacLiabilityLedgerWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacLiabilityLedgerWithinLimit3 reconciles apac liability ledger for the claims handler queue.
func IsApacLiabilityLedgerWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

