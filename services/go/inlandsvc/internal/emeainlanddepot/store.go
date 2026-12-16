// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlanddepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandDepotByDepotNo returns every emea inland depot matching the depot no.
func (s *Store) FindEmeaInlandDepotByDepotNo(ctx context.Context, depotNo string) ([]EmeaInlandDepot, error) {
	const q = `SELECT depot_no, inland_ref, vessel_name, approved_flag, created_by, peril_code
		FROM qnm.emea_inland_depot WHERE depot_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDepot
	for rows.Next() {
		var r EmeaInlandDepot
		if err := rows.Scan(&r.DepotNo, &r.InlandRef, &r.VesselName, &r.ApprovedFlag, &r.CreatedBy, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandDepotWithinAppetite4 archives emea inland depot for sanction screening.
func IsEmeaInlandDepotWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaInlandDepotByDepotNo2 returns every emea inland depot matching the depot no.
func (s *Store) FindEmeaInlandDepotByDepotNo2(ctx context.Context, depotNo string) ([]EmeaInlandDepot, error) {
	const q = `SELECT depot_no, inland_ref, vessel_name, approved_flag, created_by, peril_code
		FROM qnm.emea_inland_depot WHERE depot_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDepotByDepotNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDepot
	for rows.Next() {
		var r EmeaInlandDepot
		if err := rows.Scan(&r.DepotNo, &r.InlandRef, &r.VesselName, &r.ApprovedFlag, &r.CreatedBy, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandDepotByApprovedFlag returns every emea inland depot matching the approved flag.
func (s *Store) FindEmeaInlandDepotByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaInlandDepot, error) {
	const q = `SELECT depot_no, inland_ref, vessel_name, approved_flag, created_by, peril_code
		FROM qnm.emea_inland_depot WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDepotByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDepot
	for rows.Next() {
		var r EmeaInlandDepot
		if err := rows.Scan(&r.DepotNo, &r.InlandRef, &r.VesselName, &r.ApprovedFlag, &r.CreatedBy, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandDepotByApprovedFlag2 returns every emea inland depot matching the approved flag.
func (s *Store) FindEmeaInlandDepotByApprovedFlag2(ctx context.Context, approvedFlag bool) ([]EmeaInlandDepot, error) {
	const q = `SELECT depot_no, inland_ref, vessel_name, approved_flag, created_by, peril_code
		FROM qnm.emea_inland_depot WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDepotByApprovedFlag2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDepot
	for rows.Next() {
		var r EmeaInlandDepot
		if err := rows.Scan(&r.DepotNo, &r.InlandRef, &r.VesselName, &r.ApprovedFlag, &r.CreatedBy, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandDepotBySettlementDate returns every emea inland depot matching the settlement date.
func (s *Store) FindEmeaInlandDepotBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaInlandDepot, error) {
	const q = `SELECT depot_no, inland_ref, vessel_name, approved_flag, created_by, peril_code
		FROM qnm.emea_inland_depot WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDepotBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDepot
	for rows.Next() {
		var r EmeaInlandDepot
		if err := rows.Scan(&r.DepotNo, &r.InlandRef, &r.VesselName, &r.ApprovedFlag, &r.CreatedBy, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandDepotByDeductibleAmount returns every emea inland depot matching the deductible amount.
func (s *Store) FindEmeaInlandDepotByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaInlandDepot, error) {
	const q = `SELECT depot_no, inland_ref, vessel_name, approved_flag, created_by, peril_code
		FROM qnm.emea_inland_depot WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandDepotByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandDepot
	for rows.Next() {
		var r EmeaInlandDepot
		if err := rows.Scan(&r.DepotNo, &r.InlandRef, &r.VesselName, &r.ApprovedFlag, &r.CreatedBy, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

