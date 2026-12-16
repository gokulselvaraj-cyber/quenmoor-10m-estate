// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads cargo instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoInstalmentByInstalmentNo returns every cargo instalment matching the instalment no.
func (s *Store) FindCargoInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]CargoInstalment, error) {
	const q = `SELECT instalment_no, cargo_ref, cargo_class, cancelled_flag, settlement_date, expiry_date
		FROM qnm.cargo_instalment WHERE instalment_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []CargoInstalment
	for rows.Next() {
		var r CargoInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.CargoRef, &r.CargoClass, &r.CancelledFlag, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoInstalmentBySurveyorRef returns every cargo instalment matching the surveyor ref.
func (s *Store) FindCargoInstalmentBySurveyorRef(ctx context.Context, surveyorRef string) ([]CargoInstalment, error) {
	const q = `SELECT instalment_no, cargo_ref, cargo_class, cancelled_flag, settlement_date, expiry_date
		FROM qnm.cargo_instalment WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoInstalmentBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []CargoInstalment
	for rows.Next() {
		var r CargoInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.CargoRef, &r.CargoClass, &r.CancelledFlag, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoInstalmentBySettlementDate returns every cargo instalment matching the settlement date.
func (s *Store) FindCargoInstalmentBySettlementDate(ctx context.Context, settlementDate time.Time) ([]CargoInstalment, error) {
	const q = `SELECT instalment_no, cargo_ref, cargo_class, cancelled_flag, settlement_date, expiry_date
		FROM qnm.cargo_instalment WHERE settlement_date = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindCargoInstalmentBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []CargoInstalment
	for rows.Next() {
		var r CargoInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.CargoRef, &r.CargoClass, &r.CancelledFlag, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoInstalmentBySurveyorRef2 returns every cargo instalment matching the surveyor ref.
func (s *Store) FindCargoInstalmentBySurveyorRef2(ctx context.Context, surveyorRef string) ([]CargoInstalment, error) {
	const q = `SELECT instalment_no, cargo_ref, cargo_class, cancelled_flag, settlement_date, expiry_date
		FROM qnm.cargo_instalment WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoInstalmentBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []CargoInstalment
	for rows.Next() {
		var r CargoInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.CargoRef, &r.CargoClass, &r.CancelledFlag, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoInstalmentBySettlementDate2 returns every cargo instalment matching the settlement date.
func (s *Store) FindCargoInstalmentBySettlementDate2(ctx context.Context, settlementDate time.Time) ([]CargoInstalment, error) {
	const q = `SELECT instalment_no, cargo_ref, cargo_class, cancelled_flag, settlement_date, expiry_date
		FROM qnm.cargo_instalment WHERE settlement_date = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindCargoInstalmentBySettlementDate2: %w", err)
	}
	defer rows.Close()
	var out []CargoInstalment
	for rows.Next() {
		var r CargoInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.CargoRef, &r.CargoClass, &r.CancelledFlag, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoInstalmentWithinAuthority4 posts cargo instalment for the claims handler queue.
func IsCargoInstalmentWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindCargoInstalmentByRatePct returns every cargo instalment matching the rate pct.
func (s *Store) FindCargoInstalmentByRatePct(ctx context.Context, ratePct float64) ([]CargoInstalment, error) {
	const q = `SELECT instalment_no, cargo_ref, cargo_class, cancelled_flag, settlement_date, expiry_date
		FROM qnm.cargo_instalment WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindCargoInstalmentByRatePct: %w", err)
	}
	defer rows.Close()
	var out []CargoInstalment
	for rows.Next() {
		var r CargoInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.CargoRef, &r.CargoClass, &r.CancelledFlag, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

