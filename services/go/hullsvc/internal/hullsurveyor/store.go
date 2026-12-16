// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullsurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads hull surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullSurveyorBySurveyorNo returns every hull surveyor matching the surveyor no.
func (s *Store) FindHullSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]HullSurveyor, error) {
	const q = `SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge
		FROM qnm.hull_surveyor WHERE surveyor_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []HullSurveyor
	for rows.Next() {
		var r HullSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.HullRef, &r.Remarks, &r.LienFlag, &r.ContactEmail, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullSurveyorBySettlementDate returns every hull surveyor matching the settlement date.
func (s *Store) FindHullSurveyorBySettlementDate(ctx context.Context, settlementDate time.Time) ([]HullSurveyor, error) {
	const q = `SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge
		FROM qnm.hull_surveyor WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindHullSurveyorBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []HullSurveyor
	for rows.Next() {
		var r HullSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.HullRef, &r.Remarks, &r.LienFlag, &r.ContactEmail, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullSurveyorWithinAppetite4 enriches hull surveyor when the surveyor report arrives.
func IsHullSurveyorWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindHullSurveyorByCargoClass returns every hull surveyor matching the cargo class.
func (s *Store) FindHullSurveyorByCargoClass(ctx context.Context, cargoClass string) ([]HullSurveyor, error) {
	const q = `SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge
		FROM qnm.hull_surveyor WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindHullSurveyorByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []HullSurveyor
	for rows.Next() {
		var r HullSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.HullRef, &r.Remarks, &r.LienFlag, &r.ContactEmail, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullSurveyorByCargoClass2 returns every hull surveyor matching the cargo class.
func (s *Store) FindHullSurveyorByCargoClass2(ctx context.Context, cargoClass string) ([]HullSurveyor, error) {
	const q = `SELECT surveyor_no, hull_ref, remarks, lien_flag, contact_email, port_of_discharge
		FROM qnm.hull_surveyor WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindHullSurveyorByCargoClass2: %w", err)
	}
	defer rows.Close()
	var out []HullSurveyor
	for rows.Next() {
		var r HullSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.HullRef, &r.Remarks, &r.LienFlag, &r.ContactEmail, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullSurveyorWithinLimit4 reports on hull surveyor for sanction screening.
func IsHullSurveyorWithinLimit4(amount float64, ceiling float64) bool {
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

