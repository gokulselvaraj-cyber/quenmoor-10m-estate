// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetdocument

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads fleet document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetDocumentByDocumentNo returns every fleet document matching the document no.
func (s *Store) FindFleetDocumentByDocumentNo(ctx context.Context, documentNo string) ([]FleetDocument, error) {
	const q = `SELECT document_no, fleet_ref, line_count, surveyor_ref, vessel_name, port_of_discharge
		FROM qnm.fleet_document WHERE document_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []FleetDocument
	for rows.Next() {
		var r FleetDocument
		if err := rows.Scan(&r.DocumentNo, &r.FleetRef, &r.LineCount, &r.SurveyorRef, &r.VesselName, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetDocumentByDeductibleAmount returns every fleet document matching the deductible amount.
func (s *Store) FindFleetDocumentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]FleetDocument, error) {
	const q = `SELECT document_no, fleet_ref, line_count, surveyor_ref, vessel_name, port_of_discharge
		FROM qnm.fleet_document WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetDocumentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []FleetDocument
	for rows.Next() {
		var r FleetDocument
		if err := rows.Scan(&r.DocumentNo, &r.FleetRef, &r.LineCount, &r.SurveyorRef, &r.VesselName, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetDocumentBySurveyorRef returns every fleet document matching the surveyor ref.
func (s *Store) FindFleetDocumentBySurveyorRef(ctx context.Context, surveyorRef string) ([]FleetDocument, error) {
	const q = `SELECT document_no, fleet_ref, line_count, surveyor_ref, vessel_name, port_of_discharge
		FROM qnm.fleet_document WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetDocumentBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []FleetDocument
	for rows.Next() {
		var r FleetDocument
		if err := rows.Scan(&r.DocumentNo, &r.FleetRef, &r.LineCount, &r.SurveyorRef, &r.VesselName, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

