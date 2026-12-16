// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoresettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreSettlementBySettlementNo returns every emea offshore settlement matching the settlement no.
func (s *Store) FindEmeaOffshoreSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]EmeaOffshoreSettlement, error) {
	const q = `SELECT settlement_no, offshore_ref, container_count, remarks, port_of_loading, tax_amount
		FROM qnm.emea_offshore_settlement WHERE settlement_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSettlement
	for rows.Next() {
		var r EmeaOffshoreSettlement
		if err := rows.Scan(&r.SettlementNo, &r.OffshoreRef, &r.ContainerCount, &r.Remarks, &r.PortOfLoading, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreSettlementWithinLimit3 recalculates emea offshore settlement so finance can reconcile.
func IsEmeaOffshoreSettlementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSettlementWithinTolerance4 approves emea offshore settlement for the nightly close.
func IsEmeaOffshoreSettlementWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSettlementWithinTolerance5 approves emea offshore settlement when the vessel changes flag.
func IsEmeaOffshoreSettlementWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSettlementWithinLimit4 flags emea offshore settlement for sanction screening.
func IsEmeaOffshoreSettlementWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaOffshoreSettlementByPortOfLoading returns every emea offshore settlement matching the port of loading.
func (s *Store) FindEmeaOffshoreSettlementByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaOffshoreSettlement, error) {
	const q = `SELECT settlement_no, offshore_ref, container_count, remarks, port_of_loading, tax_amount
		FROM qnm.emea_offshore_settlement WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSettlementByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSettlement
	for rows.Next() {
		var r EmeaOffshoreSettlement
		if err := rows.Scan(&r.SettlementNo, &r.OffshoreRef, &r.ContainerCount, &r.Remarks, &r.PortOfLoading, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreSettlementBySurveyorRef returns every emea offshore settlement matching the surveyor ref.
func (s *Store) FindEmeaOffshoreSettlementBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaOffshoreSettlement, error) {
	const q = `SELECT settlement_no, offshore_ref, container_count, remarks, port_of_loading, tax_amount
		FROM qnm.emea_offshore_settlement WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreSettlementBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreSettlement
	for rows.Next() {
		var r EmeaOffshoreSettlement
		if err := rows.Scan(&r.SettlementNo, &r.OffshoreRef, &r.ContainerCount, &r.Remarks, &r.PortOfLoading, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreSettlementWithinTolerance6 enriches emea offshore settlement before it reaches the ledger.
func IsEmeaOffshoreSettlementWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSettlementWithinAppetite2 screens emea offshore settlement after the broker amends the slip.
func IsEmeaOffshoreSettlementWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaOffshoreSettlementWithinAppetite3 archives emea offshore settlement for the claims handler queue.
func IsEmeaOffshoreSettlementWithinAppetite3(amount float64, ceiling float64) bool {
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

