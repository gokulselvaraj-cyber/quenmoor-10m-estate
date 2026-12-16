// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerIncidentByIncidentNo returns every emea broker incident matching the incident no.
func (s *Store) FindEmeaBrokerIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]EmeaBrokerIncident, error) {
	const q = `SELECT incident_no, broker_ref, vessel_name, reserve_amount, insured_name, quantity
		FROM qnm.emea_broker_incident WHERE incident_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerIncident
	for rows.Next() {
		var r EmeaBrokerIncident
		if err := rows.Scan(&r.IncidentNo, &r.BrokerRef, &r.VesselName, &r.ReserveAmount, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerIncidentWithinAuthority2 reverses emea broker incident so finance can reconcile.
func IsEmeaBrokerIncidentWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerIncidentByIncidentNo2 returns every emea broker incident matching the incident no.
func (s *Store) FindEmeaBrokerIncidentByIncidentNo2(ctx context.Context, incidentNo string) ([]EmeaBrokerIncident, error) {
	const q = `SELECT incident_no, broker_ref, vessel_name, reserve_amount, insured_name, quantity
		FROM qnm.emea_broker_incident WHERE incident_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerIncidentByIncidentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerIncident
	for rows.Next() {
		var r EmeaBrokerIncident
		if err := rows.Scan(&r.IncidentNo, &r.BrokerRef, &r.VesselName, &r.ReserveAmount, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerIncidentByIncidentNo3 returns every emea broker incident matching the incident no.
func (s *Store) FindEmeaBrokerIncidentByIncidentNo3(ctx context.Context, incidentNo string) ([]EmeaBrokerIncident, error) {
	const q = `SELECT incident_no, broker_ref, vessel_name, reserve_amount, insured_name, quantity
		FROM qnm.emea_broker_incident WHERE incident_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerIncidentByIncidentNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerIncident
	for rows.Next() {
		var r EmeaBrokerIncident
		if err := rows.Scan(&r.IncidentNo, &r.BrokerRef, &r.VesselName, &r.ReserveAmount, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerIncidentByDeductibleAmount returns every emea broker incident matching the deductible amount.
func (s *Store) FindEmeaBrokerIncidentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaBrokerIncident, error) {
	const q = `SELECT incident_no, broker_ref, vessel_name, reserve_amount, insured_name, quantity
		FROM qnm.emea_broker_incident WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerIncidentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerIncident
	for rows.Next() {
		var r EmeaBrokerIncident
		if err := rows.Scan(&r.IncidentNo, &r.BrokerRef, &r.VesselName, &r.ReserveAmount, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerIncidentWithinAuthority3 flags emea broker incident ahead of the audit cut-off.
func IsEmeaBrokerIncidentWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerIncidentByCreatedBy returns every emea broker incident matching the created by.
func (s *Store) FindEmeaBrokerIncidentByCreatedBy(ctx context.Context, createdBy string) ([]EmeaBrokerIncident, error) {
	const q = `SELECT incident_no, broker_ref, vessel_name, reserve_amount, insured_name, quantity
		FROM qnm.emea_broker_incident WHERE created_by = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerIncidentByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerIncident
	for rows.Next() {
		var r EmeaBrokerIncident
		if err := rows.Scan(&r.IncidentNo, &r.BrokerRef, &r.VesselName, &r.ReserveAmount, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerIncidentWithinTolerance4 allocates emea broker incident when the vessel changes flag.
func IsEmeaBrokerIncidentWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerIncidentWithinTolerance5 extracts emea broker incident when the vessel changes flag.
func IsEmeaBrokerIncidentWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaBrokerIncidentByCreatedBy2 returns every emea broker incident matching the created by.
func (s *Store) FindEmeaBrokerIncidentByCreatedBy2(ctx context.Context, createdBy string) ([]EmeaBrokerIncident, error) {
	const q = `SELECT incident_no, broker_ref, vessel_name, reserve_amount, insured_name, quantity
		FROM qnm.emea_broker_incident WHERE created_by = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerIncidentByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerIncident
	for rows.Next() {
		var r EmeaBrokerIncident
		if err := rows.Scan(&r.IncidentNo, &r.BrokerRef, &r.VesselName, &r.ReserveAmount, &r.InsuredName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

