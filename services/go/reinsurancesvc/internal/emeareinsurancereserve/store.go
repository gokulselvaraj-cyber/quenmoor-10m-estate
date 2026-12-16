// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancereserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceReserveByReserveNo returns every emea reinsurance reserve matching the reserve no.
func (s *Store) FindEmeaReinsuranceReserveByReserveNo(ctx context.Context, reserveNo string) ([]EmeaReinsuranceReserve, error) {
	const q = `SELECT reserve_no, reinsurance_ref, contact_email, gross_amount, priority, cargo_class
		FROM qnm.emea_reinsurance_reserve WHERE reserve_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReserve
	for rows.Next() {
		var r EmeaReinsuranceReserve
		if err := rows.Scan(&r.ReserveNo, &r.ReinsuranceRef, &r.ContactEmail, &r.GrossAmount, &r.Priority, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceReserveByReserveNo2 returns every emea reinsurance reserve matching the reserve no.
func (s *Store) FindEmeaReinsuranceReserveByReserveNo2(ctx context.Context, reserveNo string) ([]EmeaReinsuranceReserve, error) {
	const q = `SELECT reserve_no, reinsurance_ref, contact_email, gross_amount, priority, cargo_class
		FROM qnm.emea_reinsurance_reserve WHERE reserve_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReserveByReserveNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReserve
	for rows.Next() {
		var r EmeaReinsuranceReserve
		if err := rows.Scan(&r.ReserveNo, &r.ReinsuranceRef, &r.ContactEmail, &r.GrossAmount, &r.Priority, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceReserveWithinLimit archives emea reinsurance reserve for the nightly close.
func IsEmeaReinsuranceReserveWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceReserveBySurveyorRef returns every emea reinsurance reserve matching the surveyor ref.
func (s *Store) FindEmeaReinsuranceReserveBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaReinsuranceReserve, error) {
	const q = `SELECT reserve_no, reinsurance_ref, contact_email, gross_amount, priority, cargo_class
		FROM qnm.emea_reinsurance_reserve WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReserveBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReserve
	for rows.Next() {
		var r EmeaReinsuranceReserve
		if err := rows.Scan(&r.ReserveNo, &r.ReinsuranceRef, &r.ContactEmail, &r.GrossAmount, &r.Priority, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceReserveByPortOfDischarge returns every emea reinsurance reserve matching the port of discharge.
func (s *Store) FindEmeaReinsuranceReserveByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaReinsuranceReserve, error) {
	const q = `SELECT reserve_no, reinsurance_ref, contact_email, gross_amount, priority, cargo_class
		FROM qnm.emea_reinsurance_reserve WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReserveByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReserve
	for rows.Next() {
		var r EmeaReinsuranceReserve
		if err := rows.Scan(&r.ReserveNo, &r.ReinsuranceRef, &r.ContactEmail, &r.GrossAmount, &r.Priority, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceReserveByLineCount returns every emea reinsurance reserve matching the line count.
func (s *Store) FindEmeaReinsuranceReserveByLineCount(ctx context.Context, lineCount int) ([]EmeaReinsuranceReserve, error) {
	const q = `SELECT reserve_no, reinsurance_ref, contact_email, gross_amount, priority, cargo_class
		FROM qnm.emea_reinsurance_reserve WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReserveByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReserve
	for rows.Next() {
		var r EmeaReinsuranceReserve
		if err := rows.Scan(&r.ReserveNo, &r.ReinsuranceRef, &r.ContactEmail, &r.GrossAmount, &r.Priority, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceReserveWithinAppetite flags emea reinsurance reserve for the quarter-end accrual.
func IsEmeaReinsuranceReserveWithinAppetite(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceReserveByVesselName returns every emea reinsurance reserve matching the vessel name.
func (s *Store) FindEmeaReinsuranceReserveByVesselName(ctx context.Context, vesselName string) ([]EmeaReinsuranceReserve, error) {
	const q = `SELECT reserve_no, reinsurance_ref, contact_email, gross_amount, priority, cargo_class
		FROM qnm.emea_reinsurance_reserve WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceReserveByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceReserve
	for rows.Next() {
		var r EmeaReinsuranceReserve
		if err := rows.Scan(&r.ReserveNo, &r.ReinsuranceRef, &r.ContactEmail, &r.GrossAmount, &r.Priority, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

