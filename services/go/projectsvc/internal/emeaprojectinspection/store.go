// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectInspectionByInspectionNo returns every emea project inspection matching the inspection no.
func (s *Store) FindEmeaProjectInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]EmeaProjectInspection, error) {
	const q = `SELECT inspection_no, project_ref, reserve_amount, insured_name, cargo_class, contact_email
		FROM qnm.emea_project_inspection WHERE inspection_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectInspection
	for rows.Next() {
		var r EmeaProjectInspection
		if err := rows.Scan(&r.InspectionNo, &r.ProjectRef, &r.ReserveAmount, &r.InsuredName, &r.CargoClass, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectInspectionWithinAuthority4 validates emea project inspection so finance can reconcile.
func IsEmeaProjectInspectionWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaProjectInspectionByReserveAmount returns every emea project inspection matching the reserve amount.
func (s *Store) FindEmeaProjectInspectionByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaProjectInspection, error) {
	const q = `SELECT inspection_no, project_ref, reserve_amount, insured_name, cargo_class, contact_email
		FROM qnm.emea_project_inspection WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectInspectionByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectInspection
	for rows.Next() {
		var r EmeaProjectInspection
		if err := rows.Scan(&r.InspectionNo, &r.ProjectRef, &r.ReserveAmount, &r.InsuredName, &r.CargoClass, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

