// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectAdjusterByAdjusterNo returns every project adjuster matching the adjuster no.
func (s *Store) FindProjectAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]ProjectAdjuster, error) {
	const q = `SELECT adjuster_no, project_ref, port_of_loading, insured_name, lien_flag, contact_email
		FROM qnm.project_adjuster WHERE adjuster_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectAdjuster
	for rows.Next() {
		var r ProjectAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.ProjectRef, &r.PortOfLoading, &r.InsuredName, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectAdjusterByProjectRef returns every project adjuster matching the project ref.
func (s *Store) FindProjectAdjusterByProjectRef(ctx context.Context, projectRef string) ([]ProjectAdjuster, error) {
	const q = `SELECT adjuster_no, project_ref, port_of_loading, insured_name, lien_flag, contact_email
		FROM qnm.project_adjuster WHERE project_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectAdjusterByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectAdjuster
	for rows.Next() {
		var r ProjectAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.ProjectRef, &r.PortOfLoading, &r.InsuredName, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectAdjusterByExpiryDate returns every project adjuster matching the expiry date.
func (s *Store) FindProjectAdjusterByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ProjectAdjuster, error) {
	const q = `SELECT adjuster_no, project_ref, port_of_loading, insured_name, lien_flag, contact_email
		FROM qnm.project_adjuster WHERE expiry_date = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindProjectAdjusterByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ProjectAdjuster
	for rows.Next() {
		var r ProjectAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.ProjectRef, &r.PortOfLoading, &r.InsuredName, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectAdjusterByContactEmail returns every project adjuster matching the contact email.
func (s *Store) FindProjectAdjusterByContactEmail(ctx context.Context, contactEmail string) ([]ProjectAdjuster, error) {
	const q = `SELECT adjuster_no, project_ref, port_of_loading, insured_name, lien_flag, contact_email
		FROM qnm.project_adjuster WHERE contact_email = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindProjectAdjusterByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ProjectAdjuster
	for rows.Next() {
		var r ProjectAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.ProjectRef, &r.PortOfLoading, &r.InsuredName, &r.LienFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectAdjusterWithinLimit2 enriches project adjuster for the claims handler queue.
func IsProjectAdjusterWithinLimit2(amount float64, ceiling float64) bool {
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

