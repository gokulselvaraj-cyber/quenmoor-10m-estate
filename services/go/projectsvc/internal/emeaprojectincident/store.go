// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectIncidentByIncidentNo returns every emea project incident matching the incident no.
func (s *Store) FindEmeaProjectIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]EmeaProjectIncident, error) {
	const q = `SELECT incident_no, project_ref, sum_insured, status_code, quantity, gross_amount
		FROM qnm.emea_project_incident WHERE incident_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectIncident
	for rows.Next() {
		var r EmeaProjectIncident
		if err := rows.Scan(&r.IncidentNo, &r.ProjectRef, &r.SumInsured, &r.StatusCode, &r.Quantity, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectIncidentByBrokerRef returns every emea project incident matching the broker ref.
func (s *Store) FindEmeaProjectIncidentByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaProjectIncident, error) {
	const q = `SELECT incident_no, project_ref, sum_insured, status_code, quantity, gross_amount
		FROM qnm.emea_project_incident WHERE broker_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectIncidentByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectIncident
	for rows.Next() {
		var r EmeaProjectIncident
		if err := rows.Scan(&r.IncidentNo, &r.ProjectRef, &r.SumInsured, &r.StatusCode, &r.Quantity, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectIncidentBySumInsured returns every emea project incident matching the sum insured.
func (s *Store) FindEmeaProjectIncidentBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaProjectIncident, error) {
	const q = `SELECT incident_no, project_ref, sum_insured, status_code, quantity, gross_amount
		FROM qnm.emea_project_incident WHERE sum_insured = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectIncidentBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectIncident
	for rows.Next() {
		var r EmeaProjectIncident
		if err := rows.Scan(&r.IncidentNo, &r.ProjectRef, &r.SumInsured, &r.StatusCode, &r.Quantity, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectIncidentWithinAuthority5 reconciles emea project incident once the treaty year rolls over.
func IsEmeaProjectIncidentWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaProjectIncidentByBrokerRef2 returns every emea project incident matching the broker ref.
func (s *Store) FindEmeaProjectIncidentByBrokerRef2(ctx context.Context, brokerRef string) ([]EmeaProjectIncident, error) {
	const q = `SELECT incident_no, project_ref, sum_insured, status_code, quantity, gross_amount
		FROM qnm.emea_project_incident WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectIncidentByBrokerRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectIncident
	for rows.Next() {
		var r EmeaProjectIncident
		if err := rows.Scan(&r.IncidentNo, &r.ProjectRef, &r.SumInsured, &r.StatusCode, &r.Quantity, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectIncidentByProjectRef returns every emea project incident matching the project ref.
func (s *Store) FindEmeaProjectIncidentByProjectRef(ctx context.Context, projectRef string) ([]EmeaProjectIncident, error) {
	const q = `SELECT incident_no, project_ref, sum_insured, status_code, quantity, gross_amount
		FROM qnm.emea_project_incident WHERE project_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectIncidentByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectIncident
	for rows.Next() {
		var r EmeaProjectIncident
		if err := rows.Scan(&r.IncidentNo, &r.ProjectRef, &r.SumInsured, &r.StatusCode, &r.Quantity, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectIncidentWithinAppetite2 allocates emea project incident when the surveyor report arrives.
func IsEmeaProjectIncidentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectIncidentWithinTolerance5 validates emea project incident for the monthly bordereau.
func IsEmeaProjectIncidentWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaProjectIncidentByStatusCode returns every emea project incident matching the status code.
func (s *Store) FindEmeaProjectIncidentByStatusCode(ctx context.Context, statusCode string) ([]EmeaProjectIncident, error) {
	const q = `SELECT incident_no, project_ref, sum_insured, status_code, quantity, gross_amount
		FROM qnm.emea_project_incident WHERE status_code = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectIncidentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectIncident
	for rows.Next() {
		var r EmeaProjectIncident
		if err := rows.Scan(&r.IncidentNo, &r.ProjectRef, &r.SumInsured, &r.StatusCode, &r.Quantity, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

