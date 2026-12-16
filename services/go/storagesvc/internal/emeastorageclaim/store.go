// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageclaim

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea storage claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageClaimByClaimNo returns every emea storage claim matching the claim no.
func (s *Store) FindEmeaStorageClaimByClaimNo(ctx context.Context, claimNo string) ([]EmeaStorageClaim, error) {
	const q = `SELECT claim_no, storage_ref, port_of_discharge, remarks, quantity, deductible_amount
		FROM qnm.emea_storage_claim WHERE claim_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageClaim
	for rows.Next() {
		var r EmeaStorageClaim
		if err := rows.Scan(&r.ClaimNo, &r.StorageRef, &r.PortOfDischarge, &r.Remarks, &r.Quantity, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageClaimBySurveyorRef returns every emea storage claim matching the surveyor ref.
func (s *Store) FindEmeaStorageClaimBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaStorageClaim, error) {
	const q = `SELECT claim_no, storage_ref, port_of_discharge, remarks, quantity, deductible_amount
		FROM qnm.emea_storage_claim WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageClaimBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageClaim
	for rows.Next() {
		var r EmeaStorageClaim
		if err := rows.Scan(&r.ClaimNo, &r.StorageRef, &r.PortOfDischarge, &r.Remarks, &r.Quantity, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageClaimByCountryCode returns every emea storage claim matching the country code.
func (s *Store) FindEmeaStorageClaimByCountryCode(ctx context.Context, countryCode string) ([]EmeaStorageClaim, error) {
	const q = `SELECT claim_no, storage_ref, port_of_discharge, remarks, quantity, deductible_amount
		FROM qnm.emea_storage_claim WHERE country_code = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageClaimByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageClaim
	for rows.Next() {
		var r EmeaStorageClaim
		if err := rows.Scan(&r.ClaimNo, &r.StorageRef, &r.PortOfDischarge, &r.Remarks, &r.Quantity, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageClaimByGrossAmount returns every emea storage claim matching the gross amount.
func (s *Store) FindEmeaStorageClaimByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaStorageClaim, error) {
	const q = `SELECT claim_no, storage_ref, port_of_discharge, remarks, quantity, deductible_amount
		FROM qnm.emea_storage_claim WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageClaimByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageClaim
	for rows.Next() {
		var r EmeaStorageClaim
		if err := rows.Scan(&r.ClaimNo, &r.StorageRef, &r.PortOfDischarge, &r.Remarks, &r.Quantity, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

