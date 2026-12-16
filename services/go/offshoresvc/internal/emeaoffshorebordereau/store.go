// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorebordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreBordereauByBordereauNo returns every emea offshore bordereau matching the bordereau no.
func (s *Store) FindEmeaOffshoreBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]EmeaOffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, expiry_date, contact_email, gross_weight_kg, voyage_ref
		FROM qnm.emea_offshore_bordereau WHERE bordereau_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreBordereau
	for rows.Next() {
		var r EmeaOffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.ExpiryDate, &r.ContactEmail, &r.GrossWeightKg, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreBordereauByCreatedBy returns every emea offshore bordereau matching the created by.
func (s *Store) FindEmeaOffshoreBordereauByCreatedBy(ctx context.Context, createdBy string) ([]EmeaOffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, expiry_date, contact_email, gross_weight_kg, voyage_ref
		FROM qnm.emea_offshore_bordereau WHERE created_by = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreBordereauByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreBordereau
	for rows.Next() {
		var r EmeaOffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.ExpiryDate, &r.ContactEmail, &r.GrossWeightKg, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreBordereauWithinAppetite2 reports on emea offshore bordereau once the treaty year rolls over.
func IsEmeaOffshoreBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreBordereauByExpiryDate returns every emea offshore bordereau matching the expiry date.
func (s *Store) FindEmeaOffshoreBordereauByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaOffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, expiry_date, contact_email, gross_weight_kg, voyage_ref
		FROM qnm.emea_offshore_bordereau WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreBordereauByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreBordereau
	for rows.Next() {
		var r EmeaOffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.ExpiryDate, &r.ContactEmail, &r.GrossWeightKg, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreBordereauByPortOfLoading returns every emea offshore bordereau matching the port of loading.
func (s *Store) FindEmeaOffshoreBordereauByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaOffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, expiry_date, contact_email, gross_weight_kg, voyage_ref
		FROM qnm.emea_offshore_bordereau WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreBordereauByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreBordereau
	for rows.Next() {
		var r EmeaOffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.ExpiryDate, &r.ContactEmail, &r.GrossWeightKg, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

