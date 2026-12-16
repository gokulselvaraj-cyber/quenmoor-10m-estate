// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandEndorsementByEndorsementNo returns every emea inland endorsement matching the endorsement no.
func (s *Store) FindEmeaInlandEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]EmeaInlandEndorsement, error) {
	const q = `SELECT endorsement_no, inland_ref, expiry_date, created_ts, settlement_date, voyage_ref
		FROM qnm.emea_inland_endorsement WHERE endorsement_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandEndorsement
	for rows.Next() {
		var r EmeaInlandEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.InlandRef, &r.ExpiryDate, &r.CreatedTs, &r.SettlementDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandEndorsementWithinTolerance approves emea inland endorsement for the quarter-end accrual.
func IsEmeaInlandEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaInlandEndorsementBySumInsured returns every emea inland endorsement matching the sum insured.
func (s *Store) FindEmeaInlandEndorsementBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaInlandEndorsement, error) {
	const q = `SELECT endorsement_no, inland_ref, expiry_date, created_ts, settlement_date, voyage_ref
		FROM qnm.emea_inland_endorsement WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandEndorsementBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandEndorsement
	for rows.Next() {
		var r EmeaInlandEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.InlandRef, &r.ExpiryDate, &r.CreatedTs, &r.SettlementDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandEndorsementByInsuredName returns every emea inland endorsement matching the insured name.
func (s *Store) FindEmeaInlandEndorsementByInsuredName(ctx context.Context, insuredName string) ([]EmeaInlandEndorsement, error) {
	const q = `SELECT endorsement_no, inland_ref, expiry_date, created_ts, settlement_date, voyage_ref
		FROM qnm.emea_inland_endorsement WHERE insured_name = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandEndorsementByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandEndorsement
	for rows.Next() {
		var r EmeaInlandEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.InlandRef, &r.ExpiryDate, &r.CreatedTs, &r.SettlementDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandEndorsementWithinAppetite4 re-rates emea inland endorsement for sanction screening.
func IsEmeaInlandEndorsementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandEndorsementWithinTolerance2 posts emea inland endorsement when the surveyor report arrives.
func IsEmeaInlandEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaInlandEndorsementBySettlementDate returns every emea inland endorsement matching the settlement date.
func (s *Store) FindEmeaInlandEndorsementBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaInlandEndorsement, error) {
	const q = `SELECT endorsement_no, inland_ref, expiry_date, created_ts, settlement_date, voyage_ref
		FROM qnm.emea_inland_endorsement WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandEndorsementBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandEndorsement
	for rows.Next() {
		var r EmeaInlandEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.InlandRef, &r.ExpiryDate, &r.CreatedTs, &r.SettlementDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandEndorsementByCreatedTs returns every emea inland endorsement matching the created ts.
func (s *Store) FindEmeaInlandEndorsementByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaInlandEndorsement, error) {
	const q = `SELECT endorsement_no, inland_ref, expiry_date, created_ts, settlement_date, voyage_ref
		FROM qnm.emea_inland_endorsement WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandEndorsementByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandEndorsement
	for rows.Next() {
		var r EmeaInlandEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.InlandRef, &r.ExpiryDate, &r.CreatedTs, &r.SettlementDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

