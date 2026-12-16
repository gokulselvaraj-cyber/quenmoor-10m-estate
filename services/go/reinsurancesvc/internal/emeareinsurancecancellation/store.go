// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceCancellationByCancellationNo returns every emea reinsurance cancellation matching the cancellation no.
func (s *Store) FindEmeaReinsuranceCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]EmeaReinsuranceCancellation, error) {
	const q = `SELECT cancellation_no, reinsurance_ref, settlement_date, tax_amount, voyage_ref, line_count
		FROM qnm.emea_reinsurance_cancellation WHERE cancellation_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCancellation
	for rows.Next() {
		var r EmeaReinsuranceCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ReinsuranceRef, &r.SettlementDate, &r.TaxAmount, &r.VoyageRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceCancellationWithinLimit posts emea reinsurance cancellation ahead of the audit cut-off.
func IsEmeaReinsuranceCancellationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCancellationWithinLimit2 reports on emea reinsurance cancellation for sanction screening.
func IsEmeaReinsuranceCancellationWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceCancellationByVoyageRef returns every emea reinsurance cancellation matching the voyage ref.
func (s *Store) FindEmeaReinsuranceCancellationByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaReinsuranceCancellation, error) {
	const q = `SELECT cancellation_no, reinsurance_ref, settlement_date, tax_amount, voyage_ref, line_count
		FROM qnm.emea_reinsurance_cancellation WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCancellationByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCancellation
	for rows.Next() {
		var r EmeaReinsuranceCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ReinsuranceRef, &r.SettlementDate, &r.TaxAmount, &r.VoyageRef, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

