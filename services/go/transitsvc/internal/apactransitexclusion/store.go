// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitexclusion

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac transit exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacTransitExclusionByExclusionNo returns every apac transit exclusion matching the exclusion no.
func (s *Store) FindApacTransitExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]ApacTransitExclusion, error) {
	const q = `SELECT exclusion_no, transit_ref, settlement_date, insured_name, port_of_discharge, gross_amount
		FROM qnm.apac_transit_exclusion WHERE exclusion_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitExclusion
	for rows.Next() {
		var r ApacTransitExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.TransitRef, &r.SettlementDate, &r.InsuredName, &r.PortOfDischarge, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacTransitExclusionByContactEmail returns every apac transit exclusion matching the contact email.
func (s *Store) FindApacTransitExclusionByContactEmail(ctx context.Context, contactEmail string) ([]ApacTransitExclusion, error) {
	const q = `SELECT exclusion_no, transit_ref, settlement_date, insured_name, port_of_discharge, gross_amount
		FROM qnm.apac_transit_exclusion WHERE contact_email = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindApacTransitExclusionByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ApacTransitExclusion
	for rows.Next() {
		var r ApacTransitExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.TransitRef, &r.SettlementDate, &r.InsuredName, &r.PortOfDischarge, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

