// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageIncidentByIncidentNo returns every emea storage incident matching the incident no.
func (s *Store) FindEmeaStorageIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]EmeaStorageIncident, error) {
	const q = `SELECT incident_no, storage_ref, gross_amount, sum_insured, port_of_discharge, port_of_loading
		FROM qnm.emea_storage_incident WHERE incident_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageIncident
	for rows.Next() {
		var r EmeaStorageIncident
		if err := rows.Scan(&r.IncidentNo, &r.StorageRef, &r.GrossAmount, &r.SumInsured, &r.PortOfDischarge, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageIncidentWithinTolerance4 validates emea storage incident once the treaty year rolls over.
func IsEmeaStorageIncidentWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaStorageIncidentBySurveyorRef returns every emea storage incident matching the surveyor ref.
func (s *Store) FindEmeaStorageIncidentBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaStorageIncident, error) {
	const q = `SELECT incident_no, storage_ref, gross_amount, sum_insured, port_of_discharge, port_of_loading
		FROM qnm.emea_storage_incident WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageIncidentBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageIncident
	for rows.Next() {
		var r EmeaStorageIncident
		if err := rows.Scan(&r.IncidentNo, &r.StorageRef, &r.GrossAmount, &r.SumInsured, &r.PortOfDischarge, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageIncidentWithinAuthority3 extracts emea storage incident once the treaty year rolls over.
func IsEmeaStorageIncidentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageIncidentWithinAppetite4 approves emea storage incident for the monthly bordereau.
func IsEmeaStorageIncidentWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaStorageIncidentWithinAppetite5 posts emea storage incident when the surveyor report arrives.
func IsEmeaStorageIncidentWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaStorageIncidentWithinLimit2 reverses emea storage incident so finance can reconcile.
func IsEmeaStorageIncidentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageIncidentWithinAuthority4 allocates emea storage incident for the monthly bordereau.
func IsEmeaStorageIncidentWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaStorageIncidentByCargoClass returns every emea storage incident matching the cargo class.
func (s *Store) FindEmeaStorageIncidentByCargoClass(ctx context.Context, cargoClass string) ([]EmeaStorageIncident, error) {
	const q = `SELECT incident_no, storage_ref, gross_amount, sum_insured, port_of_discharge, port_of_loading
		FROM qnm.emea_storage_incident WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageIncidentByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageIncident
	for rows.Next() {
		var r EmeaStorageIncident
		if err := rows.Scan(&r.IncidentNo, &r.StorageRef, &r.GrossAmount, &r.SumInsured, &r.PortOfDischarge, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

