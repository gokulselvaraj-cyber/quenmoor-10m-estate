// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectbordereau

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads project bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectBordereauByBordereauNo returns every project bordereau matching the bordereau no.
func (s *Store) FindProjectBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]ProjectBordereau, error) {
	const q = `SELECT bordereau_no, project_ref, cancelled_flag, contact_email, voyage_ref, insured_name
		FROM qnm.project_bordereau WHERE bordereau_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectBordereau
	for rows.Next() {
		var r ProjectBordereau
		if err := rows.Scan(&r.BordereauNo, &r.ProjectRef, &r.CancelledFlag, &r.ContactEmail, &r.VoyageRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectBordereauByContactEmail returns every project bordereau matching the contact email.
func (s *Store) FindProjectBordereauByContactEmail(ctx context.Context, contactEmail string) ([]ProjectBordereau, error) {
	const q = `SELECT bordereau_no, project_ref, cancelled_flag, contact_email, voyage_ref, insured_name
		FROM qnm.project_bordereau WHERE contact_email = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindProjectBordereauByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ProjectBordereau
	for rows.Next() {
		var r ProjectBordereau
		if err := rows.Scan(&r.BordereauNo, &r.ProjectRef, &r.CancelledFlag, &r.ContactEmail, &r.VoyageRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectBordereauByCancelledFlag returns every project bordereau matching the cancelled flag.
func (s *Store) FindProjectBordereauByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ProjectBordereau, error) {
	const q = `SELECT bordereau_no, project_ref, cancelled_flag, contact_email, voyage_ref, insured_name
		FROM qnm.project_bordereau WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectBordereauByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ProjectBordereau
	for rows.Next() {
		var r ProjectBordereau
		if err := rows.Scan(&r.BordereauNo, &r.ProjectRef, &r.CancelledFlag, &r.ContactEmail, &r.VoyageRef, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

