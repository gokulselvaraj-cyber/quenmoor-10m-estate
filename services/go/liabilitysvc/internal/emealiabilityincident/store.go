// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityIncidentByIncidentNo returns every emea liability incident matching the incident no.
func (s *Store) FindEmeaLiabilityIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]EmeaLiabilityIncident, error) {
	const q = `SELECT incident_no, liability_ref, lien_flag, remarks, line_count, container_count
		FROM qnm.emea_liability_incident WHERE incident_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityIncident
	for rows.Next() {
		var r EmeaLiabilityIncident
		if err := rows.Scan(&r.IncidentNo, &r.LiabilityRef, &r.LienFlag, &r.Remarks, &r.LineCount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityIncidentWithinTolerance4 allocates emea liability incident when the vessel changes flag.
func IsEmeaLiabilityIncidentWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityIncidentWithinAuthority2 reverses emea liability incident when the vessel changes flag.
func IsEmeaLiabilityIncidentWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaLiabilityIncidentByLienFlag returns every emea liability incident matching the lien flag.
func (s *Store) FindEmeaLiabilityIncidentByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaLiabilityIncident, error) {
	const q = `SELECT incident_no, liability_ref, lien_flag, remarks, line_count, container_count
		FROM qnm.emea_liability_incident WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityIncidentByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityIncident
	for rows.Next() {
		var r EmeaLiabilityIncident
		if err := rows.Scan(&r.IncidentNo, &r.LiabilityRef, &r.LienFlag, &r.Remarks, &r.LineCount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityIncidentByIncidentNo2 returns every emea liability incident matching the incident no.
func (s *Store) FindEmeaLiabilityIncidentByIncidentNo2(ctx context.Context, incidentNo string) ([]EmeaLiabilityIncident, error) {
	const q = `SELECT incident_no, liability_ref, lien_flag, remarks, line_count, container_count
		FROM qnm.emea_liability_incident WHERE incident_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityIncidentByIncidentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityIncident
	for rows.Next() {
		var r EmeaLiabilityIncident
		if err := rows.Scan(&r.IncidentNo, &r.LiabilityRef, &r.LienFlag, &r.Remarks, &r.LineCount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityIncidentWithinLimit6 validates emea liability incident after the broker amends the slip.
func IsEmeaLiabilityIncidentWithinLimit6(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityIncidentWithinAuthority3 loads emea liability incident for sanction screening.
func IsEmeaLiabilityIncidentWithinAuthority3(amount float64, ceiling float64) bool {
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

