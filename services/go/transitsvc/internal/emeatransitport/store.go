// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitport

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea transit port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitPortByPortNo returns every emea transit port matching the port no.
func (s *Store) FindEmeaTransitPortByPortNo(ctx context.Context, portNo string) ([]EmeaTransitPort, error) {
	const q = `SELECT port_no, transit_ref, contact_email, gross_weight_kg, sum_insured, expiry_date
		FROM qnm.emea_transit_port WHERE port_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPort
	for rows.Next() {
		var r EmeaTransitPort
		if err := rows.Scan(&r.PortNo, &r.TransitRef, &r.ContactEmail, &r.GrossWeightKg, &r.SumInsured, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitPortByGrossWeightKg returns every emea transit port matching the gross weight kg.
func (s *Store) FindEmeaTransitPortByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaTransitPort, error) {
	const q = `SELECT port_no, transit_ref, contact_email, gross_weight_kg, sum_insured, expiry_date
		FROM qnm.emea_transit_port WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPortByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPort
	for rows.Next() {
		var r EmeaTransitPort
		if err := rows.Scan(&r.PortNo, &r.TransitRef, &r.ContactEmail, &r.GrossWeightKg, &r.SumInsured, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitPortByCountryCode returns every emea transit port matching the country code.
func (s *Store) FindEmeaTransitPortByCountryCode(ctx context.Context, countryCode string) ([]EmeaTransitPort, error) {
	const q = `SELECT port_no, transit_ref, contact_email, gross_weight_kg, sum_insured, expiry_date
		FROM qnm.emea_transit_port WHERE country_code = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPortByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPort
	for rows.Next() {
		var r EmeaTransitPort
		if err := rows.Scan(&r.PortNo, &r.TransitRef, &r.ContactEmail, &r.GrossWeightKg, &r.SumInsured, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

