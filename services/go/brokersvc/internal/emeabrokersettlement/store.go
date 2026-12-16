// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokersettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerSettlementBySettlementNo returns every emea broker settlement matching the settlement no.
func (s *Store) FindEmeaBrokerSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]EmeaBrokerSettlement, error) {
	const q = `SELECT settlement_no, broker_ref, cancelled_flag, contact_email, sum_insured, container_count
		FROM qnm.emea_broker_settlement WHERE settlement_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSettlement
	for rows.Next() {
		var r EmeaBrokerSettlement
		if err := rows.Scan(&r.SettlementNo, &r.BrokerRef, &r.CancelledFlag, &r.ContactEmail, &r.SumInsured, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerSettlementByPriority returns every emea broker settlement matching the priority.
func (s *Store) FindEmeaBrokerSettlementByPriority(ctx context.Context, priority int) ([]EmeaBrokerSettlement, error) {
	const q = `SELECT settlement_no, broker_ref, cancelled_flag, contact_email, sum_insured, container_count
		FROM qnm.emea_broker_settlement WHERE priority = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSettlementByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSettlement
	for rows.Next() {
		var r EmeaBrokerSettlement
		if err := rows.Scan(&r.SettlementNo, &r.BrokerRef, &r.CancelledFlag, &r.ContactEmail, &r.SumInsured, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerSettlementWithinAuthority reverses emea broker settlement for the claims handler queue.
func IsEmeaBrokerSettlementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSettlementWithinAuthority2 archives emea broker settlement once the treaty year rolls over.
func IsEmeaBrokerSettlementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSettlementWithinAppetite4 re-rates emea broker settlement for the nightly close.
func IsEmeaBrokerSettlementWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerSettlementByVesselName returns every emea broker settlement matching the vessel name.
func (s *Store) FindEmeaBrokerSettlementByVesselName(ctx context.Context, vesselName string) ([]EmeaBrokerSettlement, error) {
	const q = `SELECT settlement_no, broker_ref, cancelled_flag, contact_email, sum_insured, container_count
		FROM qnm.emea_broker_settlement WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSettlementByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSettlement
	for rows.Next() {
		var r EmeaBrokerSettlement
		if err := rows.Scan(&r.SettlementNo, &r.BrokerRef, &r.CancelledFlag, &r.ContactEmail, &r.SumInsured, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerSettlementByContactEmail returns every emea broker settlement matching the contact email.
func (s *Store) FindEmeaBrokerSettlementByContactEmail(ctx context.Context, contactEmail string) ([]EmeaBrokerSettlement, error) {
	const q = `SELECT settlement_no, broker_ref, cancelled_flag, contact_email, sum_insured, container_count
		FROM qnm.emea_broker_settlement WHERE contact_email = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSettlementByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSettlement
	for rows.Next() {
		var r EmeaBrokerSettlement
		if err := rows.Scan(&r.SettlementNo, &r.BrokerRef, &r.CancelledFlag, &r.ContactEmail, &r.SumInsured, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerSettlementBySumInsured returns every emea broker settlement matching the sum insured.
func (s *Store) FindEmeaBrokerSettlementBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaBrokerSettlement, error) {
	const q = `SELECT settlement_no, broker_ref, cancelled_flag, contact_email, sum_insured, container_count
		FROM qnm.emea_broker_settlement WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerSettlementBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerSettlement
	for rows.Next() {
		var r EmeaBrokerSettlement
		if err := rows.Scan(&r.SettlementNo, &r.BrokerRef, &r.CancelledFlag, &r.ContactEmail, &r.SumInsured, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

