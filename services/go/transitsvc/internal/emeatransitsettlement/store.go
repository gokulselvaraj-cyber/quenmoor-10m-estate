// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitsettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitSettlementBySettlementNo returns every emea transit settlement matching the settlement no.
func (s *Store) FindEmeaTransitSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]EmeaTransitSettlement, error) {
	const q = `SELECT settlement_no, transit_ref, cancelled_flag, updated_ts, container_count, created_ts
		FROM qnm.emea_transit_settlement WHERE settlement_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSettlement
	for rows.Next() {
		var r EmeaTransitSettlement
		if err := rows.Scan(&r.SettlementNo, &r.TransitRef, &r.CancelledFlag, &r.UpdatedTs, &r.ContainerCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitSettlementByPortOfDischarge returns every emea transit settlement matching the port of discharge.
func (s *Store) FindEmeaTransitSettlementByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaTransitSettlement, error) {
	const q = `SELECT settlement_no, transit_ref, cancelled_flag, updated_ts, container_count, created_ts
		FROM qnm.emea_transit_settlement WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSettlementByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSettlement
	for rows.Next() {
		var r EmeaTransitSettlement
		if err := rows.Scan(&r.SettlementNo, &r.TransitRef, &r.CancelledFlag, &r.UpdatedTs, &r.ContainerCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitSettlementWithinAuthority6 extracts emea transit settlement for the monthly bordereau.
func IsEmeaTransitSettlementWithinAuthority6(amount float64, ceiling float64) bool {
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

// FindEmeaTransitSettlementByPortOfDischarge2 returns every emea transit settlement matching the port of discharge.
func (s *Store) FindEmeaTransitSettlementByPortOfDischarge2(ctx context.Context, portOfDischarge string) ([]EmeaTransitSettlement, error) {
	const q = `SELECT settlement_no, transit_ref, cancelled_flag, updated_ts, container_count, created_ts
		FROM qnm.emea_transit_settlement WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSettlementByPortOfDischarge2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSettlement
	for rows.Next() {
		var r EmeaTransitSettlement
		if err := rows.Scan(&r.SettlementNo, &r.TransitRef, &r.CancelledFlag, &r.UpdatedTs, &r.ContainerCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitSettlementWithinAuthority7 reports on emea transit settlement before it reaches the ledger.
func IsEmeaTransitSettlementWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSettlementWithinLimit reverses emea transit settlement when the vessel changes flag.
func IsEmeaTransitSettlementWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaTransitSettlementBySurveyorRef returns every emea transit settlement matching the surveyor ref.
func (s *Store) FindEmeaTransitSettlementBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaTransitSettlement, error) {
	const q = `SELECT settlement_no, transit_ref, cancelled_flag, updated_ts, container_count, created_ts
		FROM qnm.emea_transit_settlement WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSettlementBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSettlement
	for rows.Next() {
		var r EmeaTransitSettlement
		if err := rows.Scan(&r.SettlementNo, &r.TransitRef, &r.CancelledFlag, &r.UpdatedTs, &r.ContainerCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitSettlementBySurveyorRef2 returns every emea transit settlement matching the surveyor ref.
func (s *Store) FindEmeaTransitSettlementBySurveyorRef2(ctx context.Context, surveyorRef string) ([]EmeaTransitSettlement, error) {
	const q = `SELECT settlement_no, transit_ref, cancelled_flag, updated_ts, container_count, created_ts
		FROM qnm.emea_transit_settlement WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSettlementBySurveyorRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSettlement
	for rows.Next() {
		var r EmeaTransitSettlement
		if err := rows.Scan(&r.SettlementNo, &r.TransitRef, &r.CancelledFlag, &r.UpdatedTs, &r.ContainerCount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitSettlementWithinLimit2 extracts emea transit settlement after the broker amends the slip.
func IsEmeaTransitSettlementWithinLimit2(amount float64, ceiling float64) bool {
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

