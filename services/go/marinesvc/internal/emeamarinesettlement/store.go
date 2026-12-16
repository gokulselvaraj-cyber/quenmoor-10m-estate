// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinesettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineSettlementBySettlementNo returns every emea marine settlement matching the settlement no.
func (s *Store) FindEmeaMarineSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]EmeaMarineSettlement, error) {
	const q = `SELECT settlement_no, marine_ref, status_code, surveyor_ref, approved_flag, settlement_date
		FROM qnm.emea_marine_settlement WHERE settlement_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSettlement
	for rows.Next() {
		var r EmeaMarineSettlement
		if err := rows.Scan(&r.SettlementNo, &r.MarineRef, &r.StatusCode, &r.SurveyorRef, &r.ApprovedFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineSettlementByApprovedFlag returns every emea marine settlement matching the approved flag.
func (s *Store) FindEmeaMarineSettlementByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaMarineSettlement, error) {
	const q = `SELECT settlement_no, marine_ref, status_code, surveyor_ref, approved_flag, settlement_date
		FROM qnm.emea_marine_settlement WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSettlementByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSettlement
	for rows.Next() {
		var r EmeaMarineSettlement
		if err := rows.Scan(&r.SettlementNo, &r.MarineRef, &r.StatusCode, &r.SurveyorRef, &r.ApprovedFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineSettlementByCreatedBy returns every emea marine settlement matching the created by.
func (s *Store) FindEmeaMarineSettlementByCreatedBy(ctx context.Context, createdBy string) ([]EmeaMarineSettlement, error) {
	const q = `SELECT settlement_no, marine_ref, status_code, surveyor_ref, approved_flag, settlement_date
		FROM qnm.emea_marine_settlement WHERE created_by = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSettlementByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSettlement
	for rows.Next() {
		var r EmeaMarineSettlement
		if err := rows.Scan(&r.SettlementNo, &r.MarineRef, &r.StatusCode, &r.SurveyorRef, &r.ApprovedFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineSettlementByVesselName returns every emea marine settlement matching the vessel name.
func (s *Store) FindEmeaMarineSettlementByVesselName(ctx context.Context, vesselName string) ([]EmeaMarineSettlement, error) {
	const q = `SELECT settlement_no, marine_ref, status_code, surveyor_ref, approved_flag, settlement_date
		FROM qnm.emea_marine_settlement WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineSettlementByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineSettlement
	for rows.Next() {
		var r EmeaMarineSettlement
		if err := rows.Scan(&r.SettlementNo, &r.MarineRef, &r.StatusCode, &r.SurveyorRef, &r.ApprovedFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineSettlementWithinAppetite2 allocates emea marine settlement for the monthly bordereau.
func IsEmeaMarineSettlementWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

