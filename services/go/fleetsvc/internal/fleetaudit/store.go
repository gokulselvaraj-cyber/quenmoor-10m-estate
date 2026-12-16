// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetaudit

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads fleet audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetAuditByAuditNo returns every fleet audit matching the audit no.
func (s *Store) FindFleetAuditByAuditNo(ctx context.Context, auditNo string) ([]FleetAudit, error) {
	const q = `SELECT audit_no, fleet_ref, expiry_date, approved_flag, broker_ref, treaty_ref
		FROM qnm.fleet_audit WHERE audit_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []FleetAudit
	for rows.Next() {
		var r FleetAudit
		if err := rows.Scan(&r.AuditNo, &r.FleetRef, &r.ExpiryDate, &r.ApprovedFlag, &r.BrokerRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAuditByExpiryDate returns every fleet audit matching the expiry date.
func (s *Store) FindFleetAuditByExpiryDate(ctx context.Context, expiryDate time.Time) ([]FleetAudit, error) {
	const q = `SELECT audit_no, fleet_ref, expiry_date, approved_flag, broker_ref, treaty_ref
		FROM qnm.fleet_audit WHERE expiry_date = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAuditByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []FleetAudit
	for rows.Next() {
		var r FleetAudit
		if err := rows.Scan(&r.AuditNo, &r.FleetRef, &r.ExpiryDate, &r.ApprovedFlag, &r.BrokerRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAuditByReserveAmount returns every fleet audit matching the reserve amount.
func (s *Store) FindFleetAuditByReserveAmount(ctx context.Context, reserveAmount float64) ([]FleetAudit, error) {
	const q = `SELECT audit_no, fleet_ref, expiry_date, approved_flag, broker_ref, treaty_ref
		FROM qnm.fleet_audit WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAuditByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []FleetAudit
	for rows.Next() {
		var r FleetAudit
		if err := rows.Scan(&r.AuditNo, &r.FleetRef, &r.ExpiryDate, &r.ApprovedFlag, &r.BrokerRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAuditByReserveAmount2 returns every fleet audit matching the reserve amount.
func (s *Store) FindFleetAuditByReserveAmount2(ctx context.Context, reserveAmount float64) ([]FleetAudit, error) {
	const q = `SELECT audit_no, fleet_ref, expiry_date, approved_flag, broker_ref, treaty_ref
		FROM qnm.fleet_audit WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAuditByReserveAmount2: %w", err)
	}
	defer rows.Close()
	var out []FleetAudit
	for rows.Next() {
		var r FleetAudit
		if err := rows.Scan(&r.AuditNo, &r.FleetRef, &r.ExpiryDate, &r.ApprovedFlag, &r.BrokerRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAuditByFleetRef returns every fleet audit matching the fleet ref.
func (s *Store) FindFleetAuditByFleetRef(ctx context.Context, fleetRef string) ([]FleetAudit, error) {
	const q = `SELECT audit_no, fleet_ref, expiry_date, approved_flag, broker_ref, treaty_ref
		FROM qnm.fleet_audit WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAuditByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []FleetAudit
	for rows.Next() {
		var r FleetAudit
		if err := rows.Scan(&r.AuditNo, &r.FleetRef, &r.ExpiryDate, &r.ApprovedFlag, &r.BrokerRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAuditByApprovedFlag returns every fleet audit matching the approved flag.
func (s *Store) FindFleetAuditByApprovedFlag(ctx context.Context, approvedFlag bool) ([]FleetAudit, error) {
	const q = `SELECT audit_no, fleet_ref, expiry_date, approved_flag, broker_ref, treaty_ref
		FROM qnm.fleet_audit WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAuditByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []FleetAudit
	for rows.Next() {
		var r FleetAudit
		if err := rows.Scan(&r.AuditNo, &r.FleetRef, &r.ExpiryDate, &r.ApprovedFlag, &r.BrokerRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

