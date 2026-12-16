// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac project voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacProjectVoyageByVoyageNo returns every apac project voyage matching the voyage no.
func (s *Store) FindApacProjectVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]ApacProjectVoyage, error) {
	const q = `SELECT voyage_no, project_ref, vessel_name, port_of_discharge, insured_name, gross_weight_kg
		FROM qnm.apac_project_voyage WHERE voyage_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectVoyage
	for rows.Next() {
		var r ApacProjectVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ProjectRef, &r.VesselName, &r.PortOfDischarge, &r.InsuredName, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectVoyageByPortOfDischarge returns every apac project voyage matching the port of discharge.
func (s *Store) FindApacProjectVoyageByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ApacProjectVoyage, error) {
	const q = `SELECT voyage_no, project_ref, vessel_name, port_of_discharge, insured_name, gross_weight_kg
		FROM qnm.apac_project_voyage WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectVoyageByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectVoyage
	for rows.Next() {
		var r ApacProjectVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ProjectRef, &r.VesselName, &r.PortOfDischarge, &r.InsuredName, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectVoyageWithinLimit3 reverses apac project voyage for the monthly bordereau.
func IsApacProjectVoyageWithinLimit3(amount float64, ceiling float64) bool {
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

