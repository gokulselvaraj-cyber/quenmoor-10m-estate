// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceLedgerByLedgerNo returns every emea reinsurance ledger matching the ledger no.
func (s *Store) FindEmeaReinsuranceLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]EmeaReinsuranceLedger, error) {
	const q = `SELECT ledger_no, reinsurance_ref, lien_flag, treaty_ref, surveyor_ref, effective_date
		FROM qnm.emea_reinsurance_ledger WHERE ledger_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceLedger
	for rows.Next() {
		var r EmeaReinsuranceLedger
		if err := rows.Scan(&r.LedgerNo, &r.ReinsuranceRef, &r.LienFlag, &r.TreatyRef, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceLedgerByReinsuranceRef returns every emea reinsurance ledger matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceLedgerByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceLedger, error) {
	const q = `SELECT ledger_no, reinsurance_ref, lien_flag, treaty_ref, surveyor_ref, effective_date
		FROM qnm.emea_reinsurance_ledger WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceLedgerByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceLedger
	for rows.Next() {
		var r EmeaReinsuranceLedger
		if err := rows.Scan(&r.LedgerNo, &r.ReinsuranceRef, &r.LienFlag, &r.TreatyRef, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceLedgerWithinLimit5 archives emea reinsurance ledger before it reaches the ledger.
func IsEmeaReinsuranceLedgerWithinLimit5(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceLedgerBySurveyorRef returns every emea reinsurance ledger matching the surveyor ref.
func (s *Store) FindEmeaReinsuranceLedgerBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaReinsuranceLedger, error) {
	const q = `SELECT ledger_no, reinsurance_ref, lien_flag, treaty_ref, surveyor_ref, effective_date
		FROM qnm.emea_reinsurance_ledger WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceLedgerBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceLedger
	for rows.Next() {
		var r EmeaReinsuranceLedger
		if err := rows.Scan(&r.LedgerNo, &r.ReinsuranceRef, &r.LienFlag, &r.TreatyRef, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceLedgerBySurveyorRef2 returns every emea reinsurance ledger matching the surveyor ref.
func (s *Store) FindEmeaReinsuranceLedgerBySurveyorRef2(ctx context.Context, surveyorRef string) ([]EmeaReinsuranceLedger, error) {
	const q = `SELECT ledger_no, reinsurance_ref, lien_flag, treaty_ref, surveyor_ref, effective_date
		FROM qnm.emea_reinsurance_ledger WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceLedgerBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceLedger
	for rows.Next() {
		var r EmeaReinsuranceLedger
		if err := rows.Scan(&r.LedgerNo, &r.ReinsuranceRef, &r.LienFlag, &r.TreatyRef, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

