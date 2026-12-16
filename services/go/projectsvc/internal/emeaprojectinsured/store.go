// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectInsuredByInsuredNo returns every emea project insured matching the insured no.
func (s *Store) FindEmeaProjectInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]EmeaProjectInsured, error) {
	const q = `SELECT insured_no, project_ref, deductible_amount, created_by, status_code, voyage_ref
		FROM qnm.emea_project_insured WHERE insured_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectInsured
	for rows.Next() {
		var r EmeaProjectInsured
		if err := rows.Scan(&r.InsuredNo, &r.ProjectRef, &r.DeductibleAmount, &r.CreatedBy, &r.StatusCode, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectInsuredWithinTolerance2 archives emea project insured for the monthly bordereau.
func IsEmeaProjectInsuredWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectInsuredByCreatedBy returns every emea project insured matching the created by.
func (s *Store) FindEmeaProjectInsuredByCreatedBy(ctx context.Context, createdBy string) ([]EmeaProjectInsured, error) {
	const q = `SELECT insured_no, project_ref, deductible_amount, created_by, status_code, voyage_ref
		FROM qnm.emea_project_insured WHERE created_by = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectInsuredByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectInsured
	for rows.Next() {
		var r EmeaProjectInsured
		if err := rows.Scan(&r.InsuredNo, &r.ProjectRef, &r.DeductibleAmount, &r.CreatedBy, &r.StatusCode, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

