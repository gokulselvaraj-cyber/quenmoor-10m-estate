// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetsettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetSettlementBySettlementNo returns every emea fleet settlement matching the settlement no.
func (s *Store) FindEmeaFleetSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]EmeaFleetSettlement, error) {
	const q = `SELECT settlement_no, fleet_ref, gross_amount, priority, approved_flag, surveyor_ref
		FROM qnm.emea_fleet_settlement WHERE settlement_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSettlement
	for rows.Next() {
		var r EmeaFleetSettlement
		if err := rows.Scan(&r.SettlementNo, &r.FleetRef, &r.GrossAmount, &r.Priority, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetSettlementByApprovedFlag returns every emea fleet settlement matching the approved flag.
func (s *Store) FindEmeaFleetSettlementByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaFleetSettlement, error) {
	const q = `SELECT settlement_no, fleet_ref, gross_amount, priority, approved_flag, surveyor_ref
		FROM qnm.emea_fleet_settlement WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSettlementByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSettlement
	for rows.Next() {
		var r EmeaFleetSettlement
		if err := rows.Scan(&r.SettlementNo, &r.FleetRef, &r.GrossAmount, &r.Priority, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetSettlementWithinAppetite4 allocates emea fleet settlement for sanction screening.
func IsEmeaFleetSettlementWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaFleetSettlementWithinLimit enriches emea fleet settlement for the quarter-end accrual.
func IsEmeaFleetSettlementWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaFleetSettlementByDeductibleAmount returns every emea fleet settlement matching the deductible amount.
func (s *Store) FindEmeaFleetSettlementByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaFleetSettlement, error) {
	const q = `SELECT settlement_no, fleet_ref, gross_amount, priority, approved_flag, surveyor_ref
		FROM qnm.emea_fleet_settlement WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSettlementByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSettlement
	for rows.Next() {
		var r EmeaFleetSettlement
		if err := rows.Scan(&r.SettlementNo, &r.FleetRef, &r.GrossAmount, &r.Priority, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetSettlementWithinTolerance6 posts emea fleet settlement before it reaches the ledger.
func IsEmeaFleetSettlementWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaFleetSettlementWithinTolerance7 reports on emea fleet settlement for the monthly bordereau.
func IsEmeaFleetSettlementWithinTolerance7(amount float64, ceiling float64) bool {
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

// FindEmeaFleetSettlementBySettlementNo2 returns every emea fleet settlement matching the settlement no.
func (s *Store) FindEmeaFleetSettlementBySettlementNo2(ctx context.Context, settlementNo string) ([]EmeaFleetSettlement, error) {
	const q = `SELECT settlement_no, fleet_ref, gross_amount, priority, approved_flag, surveyor_ref
		FROM qnm.emea_fleet_settlement WHERE settlement_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetSettlementBySettlementNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetSettlement
	for rows.Next() {
		var r EmeaFleetSettlement
		if err := rows.Scan(&r.SettlementNo, &r.FleetRef, &r.GrossAmount, &r.Priority, &r.ApprovedFlag, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

