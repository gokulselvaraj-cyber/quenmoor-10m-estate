// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoresettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreSettlementBySettlementNo returns every offshore settlement matching the settlement no.
func (s *Store) FindOffshoreSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]OffshoreSettlement, error) {
	const q = `SELECT settlement_no, offshore_ref, port_of_discharge, reserve_amount, tax_amount, priority
		FROM qnm.offshore_settlement WHERE settlement_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSettlement
	for rows.Next() {
		var r OffshoreSettlement
		if err := rows.Scan(&r.SettlementNo, &r.OffshoreRef, &r.PortOfDischarge, &r.ReserveAmount, &r.TaxAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreSettlementBySettlementNo2 returns every offshore settlement matching the settlement no.
func (s *Store) FindOffshoreSettlementBySettlementNo2(ctx context.Context, settlementNo string) ([]OffshoreSettlement, error) {
	const q = `SELECT settlement_no, offshore_ref, port_of_discharge, reserve_amount, tax_amount, priority
		FROM qnm.offshore_settlement WHERE settlement_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSettlementBySettlementNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSettlement
	for rows.Next() {
		var r OffshoreSettlement
		if err := rows.Scan(&r.SettlementNo, &r.OffshoreRef, &r.PortOfDischarge, &r.ReserveAmount, &r.TaxAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreSettlementWithinAuthority2 enriches offshore settlement when the surveyor report arrives.
func IsOffshoreSettlementWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindOffshoreSettlementByBrokerRef returns every offshore settlement matching the broker ref.
func (s *Store) FindOffshoreSettlementByBrokerRef(ctx context.Context, brokerRef string) ([]OffshoreSettlement, error) {
	const q = `SELECT settlement_no, offshore_ref, port_of_discharge, reserve_amount, tax_amount, priority
		FROM qnm.offshore_settlement WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreSettlementByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreSettlement
	for rows.Next() {
		var r OffshoreSettlement
		if err := rows.Scan(&r.SettlementNo, &r.OffshoreRef, &r.PortOfDischarge, &r.ReserveAmount, &r.TaxAmount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

