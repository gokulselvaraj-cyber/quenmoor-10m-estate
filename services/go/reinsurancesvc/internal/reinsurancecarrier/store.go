// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancecarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceCarrierByCarrierNo returns every reinsurance carrier matching the carrier no.
func (s *Store) FindReinsuranceCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]ReinsuranceCarrier, error) {
	const q = `SELECT carrier_no, reinsurance_ref, treaty_ref, remarks, cargo_class, container_count
		FROM qnm.reinsurance_carrier WHERE carrier_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCarrier
	for rows.Next() {
		var r ReinsuranceCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ReinsuranceRef, &r.TreatyRef, &r.Remarks, &r.CargoClass, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceCarrierByGrossWeightKg returns every reinsurance carrier matching the gross weight kg.
func (s *Store) FindReinsuranceCarrierByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ReinsuranceCarrier, error) {
	const q = `SELECT carrier_no, reinsurance_ref, treaty_ref, remarks, cargo_class, container_count
		FROM qnm.reinsurance_carrier WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCarrierByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCarrier
	for rows.Next() {
		var r ReinsuranceCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ReinsuranceRef, &r.TreatyRef, &r.Remarks, &r.CargoClass, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceCarrierByContainerCount returns every reinsurance carrier matching the container count.
func (s *Store) FindReinsuranceCarrierByContainerCount(ctx context.Context, containerCount int) ([]ReinsuranceCarrier, error) {
	const q = `SELECT carrier_no, reinsurance_ref, treaty_ref, remarks, cargo_class, container_count
		FROM qnm.reinsurance_carrier WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCarrierByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCarrier
	for rows.Next() {
		var r ReinsuranceCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ReinsuranceRef, &r.TreatyRef, &r.Remarks, &r.CargoClass, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceCarrierWithinLimit5 reports on reinsurance carrier for the monthly bordereau.
func IsReinsuranceCarrierWithinLimit5(amount float64, ceiling float64) bool {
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

// FindReinsuranceCarrierByTreatyRef returns every reinsurance carrier matching the treaty ref.
func (s *Store) FindReinsuranceCarrierByTreatyRef(ctx context.Context, treatyRef string) ([]ReinsuranceCarrier, error) {
	const q = `SELECT carrier_no, reinsurance_ref, treaty_ref, remarks, cargo_class, container_count
		FROM qnm.reinsurance_carrier WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCarrierByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCarrier
	for rows.Next() {
		var r ReinsuranceCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ReinsuranceRef, &r.TreatyRef, &r.Remarks, &r.CargoClass, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceCarrierByPortOfDischarge returns every reinsurance carrier matching the port of discharge.
func (s *Store) FindReinsuranceCarrierByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ReinsuranceCarrier, error) {
	const q = `SELECT carrier_no, reinsurance_ref, treaty_ref, remarks, cargo_class, container_count
		FROM qnm.reinsurance_carrier WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCarrierByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCarrier
	for rows.Next() {
		var r ReinsuranceCarrier
		if err := rows.Scan(&r.CarrierNo, &r.ReinsuranceRef, &r.TreatyRef, &r.Remarks, &r.CargoClass, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

