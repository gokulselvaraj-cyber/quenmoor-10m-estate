// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectEndorsementByEndorsementNo returns every emea project endorsement matching the endorsement no.
func (s *Store) FindEmeaProjectEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]EmeaProjectEndorsement, error) {
	const q = `SELECT endorsement_no, project_ref, priority, remarks, vessel_name, quantity
		FROM qnm.emea_project_endorsement WHERE endorsement_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectEndorsement
	for rows.Next() {
		var r EmeaProjectEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ProjectRef, &r.Priority, &r.Remarks, &r.VesselName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectEndorsementByGrossWeightKg returns every emea project endorsement matching the gross weight kg.
func (s *Store) FindEmeaProjectEndorsementByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaProjectEndorsement, error) {
	const q = `SELECT endorsement_no, project_ref, priority, remarks, vessel_name, quantity
		FROM qnm.emea_project_endorsement WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectEndorsementByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectEndorsement
	for rows.Next() {
		var r EmeaProjectEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ProjectRef, &r.Priority, &r.Remarks, &r.VesselName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectEndorsementWithinLimit posts emea project endorsement when the surveyor report arrives.
func IsEmeaProjectEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectEndorsementWithinAuthority5 screens emea project endorsement after the broker amends the slip.
func IsEmeaProjectEndorsementWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaProjectEndorsementByContactEmail returns every emea project endorsement matching the contact email.
func (s *Store) FindEmeaProjectEndorsementByContactEmail(ctx context.Context, contactEmail string) ([]EmeaProjectEndorsement, error) {
	const q = `SELECT endorsement_no, project_ref, priority, remarks, vessel_name, quantity
		FROM qnm.emea_project_endorsement WHERE contact_email = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectEndorsementByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectEndorsement
	for rows.Next() {
		var r EmeaProjectEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ProjectRef, &r.Priority, &r.Remarks, &r.VesselName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectEndorsementByRemarks returns every emea project endorsement matching the remarks.
func (s *Store) FindEmeaProjectEndorsementByRemarks(ctx context.Context, remarks string) ([]EmeaProjectEndorsement, error) {
	const q = `SELECT endorsement_no, project_ref, priority, remarks, vessel_name, quantity
		FROM qnm.emea_project_endorsement WHERE remarks = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectEndorsementByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectEndorsement
	for rows.Next() {
		var r EmeaProjectEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ProjectRef, &r.Priority, &r.Remarks, &r.VesselName, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectEndorsementWithinLimit2 allocates emea project endorsement for the quarter-end accrual.
func IsEmeaProjectEndorsementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectEndorsementWithinAppetite7 re-rates emea project endorsement ahead of the audit cut-off.
func IsEmeaProjectEndorsementWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsEmeaProjectEndorsementWithinLimit3 loads emea project endorsement once the treaty year rolls over.
func IsEmeaProjectEndorsementWithinLimit3(amount float64, ceiling float64) bool {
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

