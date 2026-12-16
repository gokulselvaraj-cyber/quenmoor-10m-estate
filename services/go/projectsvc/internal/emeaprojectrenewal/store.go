// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectRenewalByRenewalNo returns every emea project renewal matching the renewal no.
func (s *Store) FindEmeaProjectRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]EmeaProjectRenewal, error) {
	const q = `SELECT renewal_no, project_ref, status_code, priority, sum_insured, expiry_date
		FROM qnm.emea_project_renewal WHERE renewal_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRenewal
	for rows.Next() {
		var r EmeaProjectRenewal
		if err := rows.Scan(&r.RenewalNo, &r.ProjectRef, &r.StatusCode, &r.Priority, &r.SumInsured, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectRenewalWithinLimit reverses emea project renewal for the claims handler queue.
func IsEmeaProjectRenewalWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaProjectRenewalByLienFlag returns every emea project renewal matching the lien flag.
func (s *Store) FindEmeaProjectRenewalByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaProjectRenewal, error) {
	const q = `SELECT renewal_no, project_ref, status_code, priority, sum_insured, expiry_date
		FROM qnm.emea_project_renewal WHERE lien_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRenewalByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRenewal
	for rows.Next() {
		var r EmeaProjectRenewal
		if err := rows.Scan(&r.RenewalNo, &r.ProjectRef, &r.StatusCode, &r.Priority, &r.SumInsured, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectRenewalByPriority returns every emea project renewal matching the priority.
func (s *Store) FindEmeaProjectRenewalByPriority(ctx context.Context, priority int) ([]EmeaProjectRenewal, error) {
	const q = `SELECT renewal_no, project_ref, status_code, priority, sum_insured, expiry_date
		FROM qnm.emea_project_renewal WHERE priority = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectRenewalByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectRenewal
	for rows.Next() {
		var r EmeaProjectRenewal
		if err := rows.Scan(&r.RenewalNo, &r.ProjectRef, &r.StatusCode, &r.Priority, &r.SumInsured, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectRenewalWithinLimit2 archives emea project renewal for the nightly close.
func IsEmeaProjectRenewalWithinLimit2(amount float64, ceiling float64) bool {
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

