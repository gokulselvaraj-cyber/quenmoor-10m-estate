// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullCommissionByCommissionNo returns every emea hull commission matching the commission no.
func (s *Store) FindEmeaHullCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]EmeaHullCommission, error) {
	const q = `SELECT commission_no, hull_ref, settlement_date, cancelled_flag, container_count, insured_name
		FROM qnm.emea_hull_commission WHERE commission_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCommission
	for rows.Next() {
		var r EmeaHullCommission
		if err := rows.Scan(&r.CommissionNo, &r.HullRef, &r.SettlementDate, &r.CancelledFlag, &r.ContainerCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullCommissionWithinAuthority2 flags emea hull commission when the surveyor report arrives.
func IsEmeaHullCommissionWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaHullCommissionByContainerCount returns every emea hull commission matching the container count.
func (s *Store) FindEmeaHullCommissionByContainerCount(ctx context.Context, containerCount int) ([]EmeaHullCommission, error) {
	const q = `SELECT commission_no, hull_ref, settlement_date, cancelled_flag, container_count, insured_name
		FROM qnm.emea_hull_commission WHERE container_count = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCommissionByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCommission
	for rows.Next() {
		var r EmeaHullCommission
		if err := rows.Scan(&r.CommissionNo, &r.HullRef, &r.SettlementDate, &r.CancelledFlag, &r.ContainerCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCommissionByInsuredName returns every emea hull commission matching the insured name.
func (s *Store) FindEmeaHullCommissionByInsuredName(ctx context.Context, insuredName string) ([]EmeaHullCommission, error) {
	const q = `SELECT commission_no, hull_ref, settlement_date, cancelled_flag, container_count, insured_name
		FROM qnm.emea_hull_commission WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCommissionByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCommission
	for rows.Next() {
		var r EmeaHullCommission
		if err := rows.Scan(&r.CommissionNo, &r.HullRef, &r.SettlementDate, &r.CancelledFlag, &r.ContainerCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCommissionByVesselName returns every emea hull commission matching the vessel name.
func (s *Store) FindEmeaHullCommissionByVesselName(ctx context.Context, vesselName string) ([]EmeaHullCommission, error) {
	const q = `SELECT commission_no, hull_ref, settlement_date, cancelled_flag, container_count, insured_name
		FROM qnm.emea_hull_commission WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCommissionByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCommission
	for rows.Next() {
		var r EmeaHullCommission
		if err := rows.Scan(&r.CommissionNo, &r.HullRef, &r.SettlementDate, &r.CancelledFlag, &r.ContainerCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCommissionByContainerCount2 returns every emea hull commission matching the container count.
func (s *Store) FindEmeaHullCommissionByContainerCount2(ctx context.Context, containerCount int) ([]EmeaHullCommission, error) {
	const q = `SELECT commission_no, hull_ref, settlement_date, cancelled_flag, container_count, insured_name
		FROM qnm.emea_hull_commission WHERE container_count = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCommissionByContainerCount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCommission
	for rows.Next() {
		var r EmeaHullCommission
		if err := rows.Scan(&r.CommissionNo, &r.HullRef, &r.SettlementDate, &r.CancelledFlag, &r.ContainerCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullCommissionWithinAuthority3 reverses emea hull commission so finance can reconcile.
func IsEmeaHullCommissionWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaHullCommissionByCancelledFlag returns every emea hull commission matching the cancelled flag.
func (s *Store) FindEmeaHullCommissionByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaHullCommission, error) {
	const q = `SELECT commission_no, hull_ref, settlement_date, cancelled_flag, container_count, insured_name
		FROM qnm.emea_hull_commission WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCommissionByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCommission
	for rows.Next() {
		var r EmeaHullCommission
		if err := rows.Scan(&r.CommissionNo, &r.HullRef, &r.SettlementDate, &r.CancelledFlag, &r.ContainerCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCommissionByGrossWeightKg returns every emea hull commission matching the gross weight kg.
func (s *Store) FindEmeaHullCommissionByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaHullCommission, error) {
	const q = `SELECT commission_no, hull_ref, settlement_date, cancelled_flag, container_count, insured_name
		FROM qnm.emea_hull_commission WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCommissionByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCommission
	for rows.Next() {
		var r EmeaHullCommission
		if err := rows.Scan(&r.CommissionNo, &r.HullRef, &r.SettlementDate, &r.CancelledFlag, &r.ContainerCount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

