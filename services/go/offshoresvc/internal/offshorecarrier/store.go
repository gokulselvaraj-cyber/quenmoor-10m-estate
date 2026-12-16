// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecarrier

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads offshore carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreCarrierByCarrierNo returns every offshore carrier matching the carrier no.
func (s *Store) FindOffshoreCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]OffshoreCarrier, error) {
	const q = `SELECT carrier_no, offshore_ref, net_amount, cargo_class, settlement_date, voyage_ref
		FROM qnm.offshore_carrier WHERE carrier_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCarrier
	for rows.Next() {
		var r OffshoreCarrier
		if err := rows.Scan(&r.CarrierNo, &r.OffshoreRef, &r.NetAmount, &r.CargoClass, &r.SettlementDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreCarrierBySettlementDate returns every offshore carrier matching the settlement date.
func (s *Store) FindOffshoreCarrierBySettlementDate(ctx context.Context, settlementDate time.Time) ([]OffshoreCarrier, error) {
	const q = `SELECT carrier_no, offshore_ref, net_amount, cargo_class, settlement_date, voyage_ref
		FROM qnm.offshore_carrier WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCarrierBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCarrier
	for rows.Next() {
		var r OffshoreCarrier
		if err := rows.Scan(&r.CarrierNo, &r.OffshoreRef, &r.NetAmount, &r.CargoClass, &r.SettlementDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreCarrierBySettlementDate2 returns every offshore carrier matching the settlement date.
func (s *Store) FindOffshoreCarrierBySettlementDate2(ctx context.Context, settlementDate time.Time) ([]OffshoreCarrier, error) {
	const q = `SELECT carrier_no, offshore_ref, net_amount, cargo_class, settlement_date, voyage_ref
		FROM qnm.offshore_carrier WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCarrierBySettlementDate2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCarrier
	for rows.Next() {
		var r OffshoreCarrier
		if err := rows.Scan(&r.CarrierNo, &r.OffshoreRef, &r.NetAmount, &r.CargoClass, &r.SettlementDate, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

