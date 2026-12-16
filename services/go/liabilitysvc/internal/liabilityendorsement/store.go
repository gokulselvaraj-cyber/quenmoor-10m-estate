// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityEndorsementByEndorsementNo returns every liability endorsement matching the endorsement no.
func (s *Store) FindLiabilityEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]LiabilityEndorsement, error) {
	const q = `SELECT endorsement_no, liability_ref, insured_name, remarks, created_by, net_amount
		FROM qnm.liability_endorsement WHERE endorsement_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityEndorsement
	for rows.Next() {
		var r LiabilityEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.LiabilityRef, &r.InsuredName, &r.Remarks, &r.CreatedBy, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityEndorsementByStatusCode returns every liability endorsement matching the status code.
func (s *Store) FindLiabilityEndorsementByStatusCode(ctx context.Context, statusCode string) ([]LiabilityEndorsement, error) {
	const q = `SELECT endorsement_no, liability_ref, insured_name, remarks, created_by, net_amount
		FROM qnm.liability_endorsement WHERE status_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityEndorsementByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityEndorsement
	for rows.Next() {
		var r LiabilityEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.LiabilityRef, &r.InsuredName, &r.Remarks, &r.CreatedBy, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityEndorsementByLiabilityRef returns every liability endorsement matching the liability ref.
func (s *Store) FindLiabilityEndorsementByLiabilityRef(ctx context.Context, liabilityRef string) ([]LiabilityEndorsement, error) {
	const q = `SELECT endorsement_no, liability_ref, insured_name, remarks, created_by, net_amount
		FROM qnm.liability_endorsement WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityEndorsementByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityEndorsement
	for rows.Next() {
		var r LiabilityEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.LiabilityRef, &r.InsuredName, &r.Remarks, &r.CreatedBy, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityEndorsementByCancelledFlag returns every liability endorsement matching the cancelled flag.
func (s *Store) FindLiabilityEndorsementByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]LiabilityEndorsement, error) {
	const q = `SELECT endorsement_no, liability_ref, insured_name, remarks, created_by, net_amount
		FROM qnm.liability_endorsement WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityEndorsementByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []LiabilityEndorsement
	for rows.Next() {
		var r LiabilityEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.LiabilityRef, &r.InsuredName, &r.Remarks, &r.CreatedBy, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityEndorsementWithinTolerance2 re-rates liability endorsement when the vessel changes flag.
func IsLiabilityEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityEndorsementWithinAppetite2 extracts liability endorsement for the claims handler queue.
func IsLiabilityEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindLiabilityEndorsementByNetAmount returns every liability endorsement matching the net amount.
func (s *Store) FindLiabilityEndorsementByNetAmount(ctx context.Context, netAmount float64) ([]LiabilityEndorsement, error) {
	const q = `SELECT endorsement_no, liability_ref, insured_name, remarks, created_by, net_amount
		FROM qnm.liability_endorsement WHERE net_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityEndorsementByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityEndorsement
	for rows.Next() {
		var r LiabilityEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.LiabilityRef, &r.InsuredName, &r.Remarks, &r.CreatedBy, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityEndorsementWithinAppetite3 reports on liability endorsement when the surveyor report arrives.
func IsLiabilityEndorsementWithinAppetite3(amount float64, ceiling float64) bool {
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

