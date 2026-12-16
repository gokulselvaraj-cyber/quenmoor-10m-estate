// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorevessel

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea offshore vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreVesselByVesselNo returns every emea offshore vessel matching the vessel no.
func (s *Store) FindEmeaOffshoreVesselByVesselNo(ctx context.Context, vesselNo string) ([]EmeaOffshoreVessel, error) {
	const q = `SELECT vessel_no, offshore_ref, settlement_date, port_of_discharge, reserve_amount, status_code
		FROM qnm.emea_offshore_vessel WHERE vessel_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreVessel
	for rows.Next() {
		var r EmeaOffshoreVessel
		if err := rows.Scan(&r.VesselNo, &r.OffshoreRef, &r.SettlementDate, &r.PortOfDischarge, &r.ReserveAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreVesselByReserveAmount returns every emea offshore vessel matching the reserve amount.
func (s *Store) FindEmeaOffshoreVesselByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaOffshoreVessel, error) {
	const q = `SELECT vessel_no, offshore_ref, settlement_date, port_of_discharge, reserve_amount, status_code
		FROM qnm.emea_offshore_vessel WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreVesselByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreVessel
	for rows.Next() {
		var r EmeaOffshoreVessel
		if err := rows.Scan(&r.VesselNo, &r.OffshoreRef, &r.SettlementDate, &r.PortOfDischarge, &r.ReserveAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreVesselByPortOfDischarge returns every emea offshore vessel matching the port of discharge.
func (s *Store) FindEmeaOffshoreVesselByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaOffshoreVessel, error) {
	const q = `SELECT vessel_no, offshore_ref, settlement_date, port_of_discharge, reserve_amount, status_code
		FROM qnm.emea_offshore_vessel WHERE port_of_discharge = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreVesselByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreVessel
	for rows.Next() {
		var r EmeaOffshoreVessel
		if err := rows.Scan(&r.VesselNo, &r.OffshoreRef, &r.SettlementDate, &r.PortOfDischarge, &r.ReserveAmount, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

