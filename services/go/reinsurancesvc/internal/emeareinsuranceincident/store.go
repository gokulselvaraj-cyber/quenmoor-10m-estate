// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceincident

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea reinsurance incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceIncidentByIncidentNo returns every emea reinsurance incident matching the incident no.
func (s *Store) FindEmeaReinsuranceIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]EmeaReinsuranceIncident, error) {
	const q = `SELECT incident_no, reinsurance_ref, tax_amount, status_code, country_code, cancelled_flag
		FROM qnm.emea_reinsurance_incident WHERE incident_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceIncident
	for rows.Next() {
		var r EmeaReinsuranceIncident
		if err := rows.Scan(&r.IncidentNo, &r.ReinsuranceRef, &r.TaxAmount, &r.StatusCode, &r.CountryCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceIncidentByReserveAmount returns every emea reinsurance incident matching the reserve amount.
func (s *Store) FindEmeaReinsuranceIncidentByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaReinsuranceIncident, error) {
	const q = `SELECT incident_no, reinsurance_ref, tax_amount, status_code, country_code, cancelled_flag
		FROM qnm.emea_reinsurance_incident WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceIncidentByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceIncident
	for rows.Next() {
		var r EmeaReinsuranceIncident
		if err := rows.Scan(&r.IncidentNo, &r.ReinsuranceRef, &r.TaxAmount, &r.StatusCode, &r.CountryCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceIncidentByContainerCount returns every emea reinsurance incident matching the container count.
func (s *Store) FindEmeaReinsuranceIncidentByContainerCount(ctx context.Context, containerCount int) ([]EmeaReinsuranceIncident, error) {
	const q = `SELECT incident_no, reinsurance_ref, tax_amount, status_code, country_code, cancelled_flag
		FROM qnm.emea_reinsurance_incident WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceIncidentByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceIncident
	for rows.Next() {
		var r EmeaReinsuranceIncident
		if err := rows.Scan(&r.IncidentNo, &r.ReinsuranceRef, &r.TaxAmount, &r.StatusCode, &r.CountryCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

