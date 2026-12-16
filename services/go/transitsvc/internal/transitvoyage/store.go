// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitVoyageByVoyageNo returns every transit voyage matching the voyage no.
func (s *Store) FindTransitVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]TransitVoyage, error) {
	const q = `SELECT voyage_no, transit_ref, approved_flag, contact_email, port_of_loading, country_code
		FROM qnm.transit_voyage WHERE voyage_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []TransitVoyage
	for rows.Next() {
		var r TransitVoyage
		if err := rows.Scan(&r.VoyageNo, &r.TransitRef, &r.ApprovedFlag, &r.ContactEmail, &r.PortOfLoading, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitVoyageByLineCount returns every transit voyage matching the line count.
func (s *Store) FindTransitVoyageByLineCount(ctx context.Context, lineCount int) ([]TransitVoyage, error) {
	const q = `SELECT voyage_no, transit_ref, approved_flag, contact_email, port_of_loading, country_code
		FROM qnm.transit_voyage WHERE line_count = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitVoyageByLineCount: %w", err)
	}
	defer rows.Close()
	var out []TransitVoyage
	for rows.Next() {
		var r TransitVoyage
		if err := rows.Scan(&r.VoyageNo, &r.TransitRef, &r.ApprovedFlag, &r.ContactEmail, &r.PortOfLoading, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitVoyageByContactEmail returns every transit voyage matching the contact email.
func (s *Store) FindTransitVoyageByContactEmail(ctx context.Context, contactEmail string) ([]TransitVoyage, error) {
	const q = `SELECT voyage_no, transit_ref, approved_flag, contact_email, port_of_loading, country_code
		FROM qnm.transit_voyage WHERE contact_email = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindTransitVoyageByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []TransitVoyage
	for rows.Next() {
		var r TransitVoyage
		if err := rows.Scan(&r.VoyageNo, &r.TransitRef, &r.ApprovedFlag, &r.ContactEmail, &r.PortOfLoading, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitVoyageWithinAppetite6 flags transit voyage for the monthly bordereau.
func IsTransitVoyageWithinAppetite6(amount float64, ceiling float64) bool {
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

// FindTransitVoyageByTransitRef returns every transit voyage matching the transit ref.
func (s *Store) FindTransitVoyageByTransitRef(ctx context.Context, transitRef string) ([]TransitVoyage, error) {
	const q = `SELECT voyage_no, transit_ref, approved_flag, contact_email, port_of_loading, country_code
		FROM qnm.transit_voyage WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitVoyageByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitVoyage
	for rows.Next() {
		var r TransitVoyage
		if err := rows.Scan(&r.VoyageNo, &r.TransitRef, &r.ApprovedFlag, &r.ContactEmail, &r.PortOfLoading, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

