// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac inland endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacInlandEndorsementByEndorsementNo returns every apac inland endorsement matching the endorsement no.
func (s *Store) FindApacInlandEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]ApacInlandEndorsement, error) {
	const q = `SELECT endorsement_no, inland_ref, line_count, remarks, broker_ref, gross_weight_kg
		FROM qnm.apac_inland_endorsement WHERE endorsement_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandEndorsement
	for rows.Next() {
		var r ApacInlandEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.InlandRef, &r.LineCount, &r.Remarks, &r.BrokerRef, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandEndorsementByCountryCode returns every apac inland endorsement matching the country code.
func (s *Store) FindApacInlandEndorsementByCountryCode(ctx context.Context, countryCode string) ([]ApacInlandEndorsement, error) {
	const q = `SELECT endorsement_no, inland_ref, line_count, remarks, broker_ref, gross_weight_kg
		FROM qnm.apac_inland_endorsement WHERE country_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandEndorsementByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandEndorsement
	for rows.Next() {
		var r ApacInlandEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.InlandRef, &r.LineCount, &r.Remarks, &r.BrokerRef, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandEndorsementByPriority returns every apac inland endorsement matching the priority.
func (s *Store) FindApacInlandEndorsementByPriority(ctx context.Context, priority int) ([]ApacInlandEndorsement, error) {
	const q = `SELECT endorsement_no, inland_ref, line_count, remarks, broker_ref, gross_weight_kg
		FROM qnm.apac_inland_endorsement WHERE priority = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandEndorsementByPriority: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandEndorsement
	for rows.Next() {
		var r ApacInlandEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.InlandRef, &r.LineCount, &r.Remarks, &r.BrokerRef, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandEndorsementWithinAppetite3 recalculates apac inland endorsement for the quarter-end accrual.
func IsApacInlandEndorsementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacInlandEndorsementWithinLimit4 recalculates apac inland endorsement so finance can reconcile.
func IsApacInlandEndorsementWithinLimit4(amount float64, ceiling float64) bool {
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

