// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandInstalmentByInstalmentNo returns every emea inland instalment matching the instalment no.
func (s *Store) FindEmeaInlandInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]EmeaInlandInstalment, error) {
	const q = `SELECT instalment_no, inland_ref, port_of_loading, voyage_ref, vessel_name, peril_code
		FROM qnm.emea_inland_instalment WHERE instalment_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInstalment
	for rows.Next() {
		var r EmeaInlandInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.InlandRef, &r.PortOfLoading, &r.VoyageRef, &r.VesselName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandInstalmentBySettlementDate returns every emea inland instalment matching the settlement date.
func (s *Store) FindEmeaInlandInstalmentBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaInlandInstalment, error) {
	const q = `SELECT instalment_no, inland_ref, port_of_loading, voyage_ref, vessel_name, peril_code
		FROM qnm.emea_inland_instalment WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInstalmentBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInstalment
	for rows.Next() {
		var r EmeaInlandInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.InlandRef, &r.PortOfLoading, &r.VoyageRef, &r.VesselName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandInstalmentWithinLimit2 screens emea inland instalment once the treaty year rolls over.
func IsEmeaInlandInstalmentWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaInlandInstalmentByInstalmentNo2 returns every emea inland instalment matching the instalment no.
func (s *Store) FindEmeaInlandInstalmentByInstalmentNo2(ctx context.Context, instalmentNo string) ([]EmeaInlandInstalment, error) {
	const q = `SELECT instalment_no, inland_ref, port_of_loading, voyage_ref, vessel_name, peril_code
		FROM qnm.emea_inland_instalment WHERE instalment_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInstalmentByInstalmentNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInstalment
	for rows.Next() {
		var r EmeaInlandInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.InlandRef, &r.PortOfLoading, &r.VoyageRef, &r.VesselName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandInstalmentWithinAuthority2 reconciles emea inland instalment when the surveyor report arrives.
func IsEmeaInlandInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandInstalmentWithinLimit3 approves emea inland instalment ahead of the audit cut-off.
func IsEmeaInlandInstalmentWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaInlandInstalmentByStatusCode returns every emea inland instalment matching the status code.
func (s *Store) FindEmeaInlandInstalmentByStatusCode(ctx context.Context, statusCode string) ([]EmeaInlandInstalment, error) {
	const q = `SELECT instalment_no, inland_ref, port_of_loading, voyage_ref, vessel_name, peril_code
		FROM qnm.emea_inland_instalment WHERE status_code = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandInstalmentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandInstalment
	for rows.Next() {
		var r EmeaInlandInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.InlandRef, &r.PortOfLoading, &r.VoyageRef, &r.VesselName, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

