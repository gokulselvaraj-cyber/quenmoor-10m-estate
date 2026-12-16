// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityVoyageByVoyageNo returns every emea liability voyage matching the voyage no.
func (s *Store) FindEmeaLiabilityVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]EmeaLiabilityVoyage, error) {
	const q = `SELECT voyage_no, liability_ref, approved_flag, remarks, currency_code, created_by
		FROM qnm.emea_liability_voyage WHERE voyage_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityVoyage
	for rows.Next() {
		var r EmeaLiabilityVoyage
		if err := rows.Scan(&r.VoyageNo, &r.LiabilityRef, &r.ApprovedFlag, &r.Remarks, &r.CurrencyCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityVoyageWithinTolerance4 extracts emea liability voyage for sanction screening.
func IsEmeaLiabilityVoyageWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityVoyageByRemarks returns every emea liability voyage matching the remarks.
func (s *Store) FindEmeaLiabilityVoyageByRemarks(ctx context.Context, remarks string) ([]EmeaLiabilityVoyage, error) {
	const q = `SELECT voyage_no, liability_ref, approved_flag, remarks, currency_code, created_by
		FROM qnm.emea_liability_voyage WHERE remarks = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityVoyageByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityVoyage
	for rows.Next() {
		var r EmeaLiabilityVoyage
		if err := rows.Scan(&r.VoyageNo, &r.LiabilityRef, &r.ApprovedFlag, &r.Remarks, &r.CurrencyCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityVoyageByVoyageNo2 returns every emea liability voyage matching the voyage no.
func (s *Store) FindEmeaLiabilityVoyageByVoyageNo2(ctx context.Context, voyageNo string) ([]EmeaLiabilityVoyage, error) {
	const q = `SELECT voyage_no, liability_ref, approved_flag, remarks, currency_code, created_by
		FROM qnm.emea_liability_voyage WHERE voyage_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityVoyageByVoyageNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityVoyage
	for rows.Next() {
		var r EmeaLiabilityVoyage
		if err := rows.Scan(&r.VoyageNo, &r.LiabilityRef, &r.ApprovedFlag, &r.Remarks, &r.CurrencyCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityVoyageByCreatedBy returns every emea liability voyage matching the created by.
func (s *Store) FindEmeaLiabilityVoyageByCreatedBy(ctx context.Context, createdBy string) ([]EmeaLiabilityVoyage, error) {
	const q = `SELECT voyage_no, liability_ref, approved_flag, remarks, currency_code, created_by
		FROM qnm.emea_liability_voyage WHERE created_by = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityVoyageByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityVoyage
	for rows.Next() {
		var r EmeaLiabilityVoyage
		if err := rows.Scan(&r.VoyageNo, &r.LiabilityRef, &r.ApprovedFlag, &r.Remarks, &r.CurrencyCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityVoyageWithinTolerance5 flags emea liability voyage for the monthly bordereau.
func IsEmeaLiabilityVoyageWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityVoyageByCurrencyCode returns every emea liability voyage matching the currency code.
func (s *Store) FindEmeaLiabilityVoyageByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaLiabilityVoyage, error) {
	const q = `SELECT voyage_no, liability_ref, approved_flag, remarks, currency_code, created_by
		FROM qnm.emea_liability_voyage WHERE currency_code = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityVoyageByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityVoyage
	for rows.Next() {
		var r EmeaLiabilityVoyage
		if err := rows.Scan(&r.VoyageNo, &r.LiabilityRef, &r.ApprovedFlag, &r.Remarks, &r.CurrencyCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

