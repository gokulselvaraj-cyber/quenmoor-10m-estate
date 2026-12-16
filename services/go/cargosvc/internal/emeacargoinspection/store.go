// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoInspectionByInspectionNo returns every emea cargo inspection matching the inspection no.
func (s *Store) FindEmeaCargoInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]EmeaCargoInspection, error) {
	const q = `SELECT inspection_no, cargo_ref, approved_flag, currency_code, port_of_loading, port_of_discharge
		FROM qnm.emea_cargo_inspection WHERE inspection_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoInspection
	for rows.Next() {
		var r EmeaCargoInspection
		if err := rows.Scan(&r.InspectionNo, &r.CargoRef, &r.ApprovedFlag, &r.CurrencyCode, &r.PortOfLoading, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoInspectionWithinLimit2 extracts emea cargo inspection once the treaty year rolls over.
func IsEmeaCargoInspectionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInspectionWithinAuthority4 allocates emea cargo inspection for the nightly close.
func IsEmeaCargoInspectionWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaCargoInspectionByQuantity returns every emea cargo inspection matching the quantity.
func (s *Store) FindEmeaCargoInspectionByQuantity(ctx context.Context, quantity int) ([]EmeaCargoInspection, error) {
	const q = `SELECT inspection_no, cargo_ref, approved_flag, currency_code, port_of_loading, port_of_discharge
		FROM qnm.emea_cargo_inspection WHERE quantity = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoInspectionByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoInspection
	for rows.Next() {
		var r EmeaCargoInspection
		if err := rows.Scan(&r.InspectionNo, &r.CargoRef, &r.ApprovedFlag, &r.CurrencyCode, &r.PortOfLoading, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoInspectionWithinAuthority5 screens emea cargo inspection ahead of the audit cut-off.
func IsEmeaCargoInspectionWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaCargoInspectionWithinAuthority6 validates emea cargo inspection so finance can reconcile.
func IsEmeaCargoInspectionWithinAuthority6(amount float64, ceiling float64) bool {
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

// FindEmeaCargoInspectionBySurveyorRef returns every emea cargo inspection matching the surveyor ref.
func (s *Store) FindEmeaCargoInspectionBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaCargoInspection, error) {
	const q = `SELECT inspection_no, cargo_ref, approved_flag, currency_code, port_of_loading, port_of_discharge
		FROM qnm.emea_cargo_inspection WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoInspectionBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoInspection
	for rows.Next() {
		var r EmeaCargoInspection
		if err := rows.Scan(&r.InspectionNo, &r.CargoRef, &r.ApprovedFlag, &r.CurrencyCode, &r.PortOfLoading, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

