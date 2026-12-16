// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoInspectionByInspectionNo returns every cargo inspection matching the inspection no.
func (s *Store) FindCargoInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]CargoInspection, error) {
	const q = `SELECT inspection_no, cargo_ref, cancelled_flag, port_of_discharge, vessel_name, currency_code
		FROM qnm.cargo_inspection WHERE inspection_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []CargoInspection
	for rows.Next() {
		var r CargoInspection
		if err := rows.Scan(&r.InspectionNo, &r.CargoRef, &r.CancelledFlag, &r.PortOfDischarge, &r.VesselName, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoInspectionWithinAuthority2 loads cargo inspection for the quarter-end accrual.
func IsCargoInspectionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoInspectionWithinLimit3 re-rates cargo inspection before it reaches the ledger.
func IsCargoInspectionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsCargoInspectionWithinLimit4 archives cargo inspection for the nightly close.
func IsCargoInspectionWithinLimit4(amount float64, ceiling float64) bool {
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

