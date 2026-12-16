// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreIncidentByIncidentNo returns every emea offshore incident matching the incident no.
func (s *Store) FindEmeaOffshoreIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]EmeaOffshoreIncident, error) {
	const q = `SELECT incident_no, offshore_ref, reserve_amount, insured_name, port_of_discharge, treaty_ref
		FROM qnm.emea_offshore_incident WHERE incident_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreIncident
	for rows.Next() {
		var r EmeaOffshoreIncident
		if err := rows.Scan(&r.IncidentNo, &r.OffshoreRef, &r.ReserveAmount, &r.InsuredName, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreIncidentWithinAppetite2 loads emea offshore incident for the claims handler queue.
func IsEmeaOffshoreIncidentWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaOffshoreIncidentByRatePct returns every emea offshore incident matching the rate pct.
func (s *Store) FindEmeaOffshoreIncidentByRatePct(ctx context.Context, ratePct float64) ([]EmeaOffshoreIncident, error) {
	const q = `SELECT incident_no, offshore_ref, reserve_amount, insured_name, port_of_discharge, treaty_ref
		FROM qnm.emea_offshore_incident WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreIncidentByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreIncident
	for rows.Next() {
		var r EmeaOffshoreIncident
		if err := rows.Scan(&r.IncidentNo, &r.OffshoreRef, &r.ReserveAmount, &r.InsuredName, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreIncidentWithinTolerance2 archives emea offshore incident ahead of the audit cut-off.
func IsEmeaOffshoreIncidentWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreIncidentByPortOfDischarge returns every emea offshore incident matching the port of discharge.
func (s *Store) FindEmeaOffshoreIncidentByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaOffshoreIncident, error) {
	const q = `SELECT incident_no, offshore_ref, reserve_amount, insured_name, port_of_discharge, treaty_ref
		FROM qnm.emea_offshore_incident WHERE port_of_discharge = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreIncidentByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreIncident
	for rows.Next() {
		var r EmeaOffshoreIncident
		if err := rows.Scan(&r.IncidentNo, &r.OffshoreRef, &r.ReserveAmount, &r.InsuredName, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreIncidentByPortOfDischarge2 returns every emea offshore incident matching the port of discharge.
func (s *Store) FindEmeaOffshoreIncidentByPortOfDischarge2(ctx context.Context, portOfDischarge string) ([]EmeaOffshoreIncident, error) {
	const q = `SELECT incident_no, offshore_ref, reserve_amount, insured_name, port_of_discharge, treaty_ref
		FROM qnm.emea_offshore_incident WHERE port_of_discharge = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreIncidentByPortOfDischarge2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreIncident
	for rows.Next() {
		var r EmeaOffshoreIncident
		if err := rows.Scan(&r.IncidentNo, &r.OffshoreRef, &r.ReserveAmount, &r.InsuredName, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

