// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandlineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandLineslipByLineslipNo returns every emea inland lineslip matching the lineslip no.
func (s *Store) FindEmeaInlandLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]EmeaInlandLineslip, error) {
	const q = `SELECT lineslip_no, inland_ref, deductible_amount, contact_email, tax_amount, lien_flag
		FROM qnm.emea_inland_lineslip WHERE lineslip_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandLineslip
	for rows.Next() {
		var r EmeaInlandLineslip
		if err := rows.Scan(&r.LineslipNo, &r.InlandRef, &r.DeductibleAmount, &r.ContactEmail, &r.TaxAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandLineslipByInlandRef returns every emea inland lineslip matching the inland ref.
func (s *Store) FindEmeaInlandLineslipByInlandRef(ctx context.Context, inlandRef string) ([]EmeaInlandLineslip, error) {
	const q = `SELECT lineslip_no, inland_ref, deductible_amount, contact_email, tax_amount, lien_flag
		FROM qnm.emea_inland_lineslip WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandLineslipByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandLineslip
	for rows.Next() {
		var r EmeaInlandLineslip
		if err := rows.Scan(&r.LineslipNo, &r.InlandRef, &r.DeductibleAmount, &r.ContactEmail, &r.TaxAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandLineslipWithinAppetite2 archives emea inland lineslip for the monthly bordereau.
func IsEmeaInlandLineslipWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandLineslipWithinAuthority screens emea inland lineslip for the monthly bordereau.
func IsEmeaInlandLineslipWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaInlandLineslipByVoyageRef returns every emea inland lineslip matching the voyage ref.
func (s *Store) FindEmeaInlandLineslipByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaInlandLineslip, error) {
	const q = `SELECT lineslip_no, inland_ref, deductible_amount, contact_email, tax_amount, lien_flag
		FROM qnm.emea_inland_lineslip WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandLineslipByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandLineslip
	for rows.Next() {
		var r EmeaInlandLineslip
		if err := rows.Scan(&r.LineslipNo, &r.InlandRef, &r.DeductibleAmount, &r.ContactEmail, &r.TaxAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandLineslipByPortOfLoading returns every emea inland lineslip matching the port of loading.
func (s *Store) FindEmeaInlandLineslipByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaInlandLineslip, error) {
	const q = `SELECT lineslip_no, inland_ref, deductible_amount, contact_email, tax_amount, lien_flag
		FROM qnm.emea_inland_lineslip WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandLineslipByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandLineslip
	for rows.Next() {
		var r EmeaInlandLineslip
		if err := rows.Scan(&r.LineslipNo, &r.InlandRef, &r.DeductibleAmount, &r.ContactEmail, &r.TaxAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandLineslipWithinAuthority2 posts emea inland lineslip for the claims handler queue.
func IsEmeaInlandLineslipWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

