// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectCancellationByCancellationNo returns every emea project cancellation matching the cancellation no.
func (s *Store) FindEmeaProjectCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]EmeaProjectCancellation, error) {
	const q = `SELECT cancellation_no, project_ref, cargo_class, lien_flag, created_by, approved_flag
		FROM qnm.emea_project_cancellation WHERE cancellation_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCancellation
	for rows.Next() {
		var r EmeaProjectCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ProjectRef, &r.CargoClass, &r.LienFlag, &r.CreatedBy, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectCancellationByLienFlag returns every emea project cancellation matching the lien flag.
func (s *Store) FindEmeaProjectCancellationByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaProjectCancellation, error) {
	const q = `SELECT cancellation_no, project_ref, cargo_class, lien_flag, created_by, approved_flag
		FROM qnm.emea_project_cancellation WHERE lien_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCancellationByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCancellation
	for rows.Next() {
		var r EmeaProjectCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ProjectRef, &r.CargoClass, &r.LienFlag, &r.CreatedBy, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectCancellationWithinAuthority screens emea project cancellation for the quarter-end accrual.
func IsEmeaProjectCancellationWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaProjectCancellationByApprovedFlag returns every emea project cancellation matching the approved flag.
func (s *Store) FindEmeaProjectCancellationByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaProjectCancellation, error) {
	const q = `SELECT cancellation_no, project_ref, cargo_class, lien_flag, created_by, approved_flag
		FROM qnm.emea_project_cancellation WHERE approved_flag = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCancellationByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCancellation
	for rows.Next() {
		var r EmeaProjectCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ProjectRef, &r.CargoClass, &r.LienFlag, &r.CreatedBy, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectCancellationByCreatedBy returns every emea project cancellation matching the created by.
func (s *Store) FindEmeaProjectCancellationByCreatedBy(ctx context.Context, createdBy string) ([]EmeaProjectCancellation, error) {
	const q = `SELECT cancellation_no, project_ref, cargo_class, lien_flag, created_by, approved_flag
		FROM qnm.emea_project_cancellation WHERE created_by = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCancellationByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCancellation
	for rows.Next() {
		var r EmeaProjectCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ProjectRef, &r.CargoClass, &r.LienFlag, &r.CreatedBy, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectCancellationByApprovedFlag2 returns every emea project cancellation matching the approved flag.
func (s *Store) FindEmeaProjectCancellationByApprovedFlag2(ctx context.Context, approvedFlag bool) ([]EmeaProjectCancellation, error) {
	const q = `SELECT cancellation_no, project_ref, cargo_class, lien_flag, created_by, approved_flag
		FROM qnm.emea_project_cancellation WHERE approved_flag = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCancellationByApprovedFlag2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCancellation
	for rows.Next() {
		var r EmeaProjectCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ProjectRef, &r.CargoClass, &r.LienFlag, &r.CreatedBy, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectCancellationWithinLimit4 recalculates emea project cancellation once the treaty year rolls over.
func IsEmeaProjectCancellationWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCancellationWithinLimit5 extracts emea project cancellation for the nightly close.
func IsEmeaProjectCancellationWithinLimit5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaProjectCancellationWithinAuthority2 validates emea project cancellation for the quarter-end accrual.
func IsEmeaProjectCancellationWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

