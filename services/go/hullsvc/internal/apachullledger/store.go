// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac hull ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullLedgerByLedgerNo returns every apac hull ledger matching the ledger no.
func (s *Store) FindApacHullLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]ApacHullLedger, error) {
	const q = `SELECT ledger_no, hull_ref, sum_insured, line_count, surveyor_ref, contact_email
		FROM qnm.apac_hull_ledger WHERE ledger_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullLedger
	for rows.Next() {
		var r ApacHullLedger
		if err := rows.Scan(&r.LedgerNo, &r.HullRef, &r.SumInsured, &r.LineCount, &r.SurveyorRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullLedgerByInsuredName returns every apac hull ledger matching the insured name.
func (s *Store) FindApacHullLedgerByInsuredName(ctx context.Context, insuredName string) ([]ApacHullLedger, error) {
	const q = `SELECT ledger_no, hull_ref, sum_insured, line_count, surveyor_ref, contact_email
		FROM qnm.apac_hull_ledger WHERE insured_name = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullLedgerByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []ApacHullLedger
	for rows.Next() {
		var r ApacHullLedger
		if err := rows.Scan(&r.LedgerNo, &r.HullRef, &r.SumInsured, &r.LineCount, &r.SurveyorRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullLedgerByInsuredName2 returns every apac hull ledger matching the insured name.
func (s *Store) FindApacHullLedgerByInsuredName2(ctx context.Context, insuredName string) ([]ApacHullLedger, error) {
	const q = `SELECT ledger_no, hull_ref, sum_insured, line_count, surveyor_ref, contact_email
		FROM qnm.apac_hull_ledger WHERE insured_name = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullLedgerByInsuredName2: %w", err)
	}
	defer rows.Close()
	var out []ApacHullLedger
	for rows.Next() {
		var r ApacHullLedger
		if err := rows.Scan(&r.LedgerNo, &r.HullRef, &r.SumInsured, &r.LineCount, &r.SurveyorRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullLedgerWithinAppetite4 reconciles apac hull ledger for sanction screening.
func IsApacHullLedgerWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacHullLedgerWithinLimit3 reverses apac hull ledger for the nightly close.
func IsApacHullLedgerWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsApacHullLedgerWithinTolerance4 flags apac hull ledger once the treaty year rolls over.
func IsApacHullLedgerWithinTolerance4(amount float64, ceiling float64) bool {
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

