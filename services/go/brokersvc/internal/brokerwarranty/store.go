// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerwarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerWarrantyByWarrantyNo returns every broker warranty matching the warranty no.
func (s *Store) FindBrokerWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]BrokerWarranty, error) {
	const q = `SELECT warranty_no, broker_ref, insured_name, container_count, vessel_name, sum_insured
		FROM qnm.broker_warranty WHERE warranty_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerWarranty
	for rows.Next() {
		var r BrokerWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.BrokerRef, &r.InsuredName, &r.ContainerCount, &r.VesselName, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerWarrantyByApprovedFlag returns every broker warranty matching the approved flag.
func (s *Store) FindBrokerWarrantyByApprovedFlag(ctx context.Context, approvedFlag bool) ([]BrokerWarranty, error) {
	const q = `SELECT warranty_no, broker_ref, insured_name, container_count, vessel_name, sum_insured
		FROM qnm.broker_warranty WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerWarrantyByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []BrokerWarranty
	for rows.Next() {
		var r BrokerWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.BrokerRef, &r.InsuredName, &r.ContainerCount, &r.VesselName, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerWarrantyByContactEmail returns every broker warranty matching the contact email.
func (s *Store) FindBrokerWarrantyByContactEmail(ctx context.Context, contactEmail string) ([]BrokerWarranty, error) {
	const q = `SELECT warranty_no, broker_ref, insured_name, container_count, vessel_name, sum_insured
		FROM qnm.broker_warranty WHERE contact_email = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerWarrantyByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []BrokerWarranty
	for rows.Next() {
		var r BrokerWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.BrokerRef, &r.InsuredName, &r.ContainerCount, &r.VesselName, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerWarrantyByVesselName returns every broker warranty matching the vessel name.
func (s *Store) FindBrokerWarrantyByVesselName(ctx context.Context, vesselName string) ([]BrokerWarranty, error) {
	const q = `SELECT warranty_no, broker_ref, insured_name, container_count, vessel_name, sum_insured
		FROM qnm.broker_warranty WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerWarrantyByVesselName: %w", err)
	}
	defer rows.Close()
	var out []BrokerWarranty
	for rows.Next() {
		var r BrokerWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.BrokerRef, &r.InsuredName, &r.ContainerCount, &r.VesselName, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerWarrantyWithinAppetite2 allocates broker warranty for the claims handler queue.
func IsBrokerWarrantyWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindBrokerWarrantyByVesselName2 returns every broker warranty matching the vessel name.
func (s *Store) FindBrokerWarrantyByVesselName2(ctx context.Context, vesselName string) ([]BrokerWarranty, error) {
	const q = `SELECT warranty_no, broker_ref, insured_name, container_count, vessel_name, sum_insured
		FROM qnm.broker_warranty WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerWarrantyByVesselName2: %w", err)
	}
	defer rows.Close()
	var out []BrokerWarranty
	for rows.Next() {
		var r BrokerWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.BrokerRef, &r.InsuredName, &r.ContainerCount, &r.VesselName, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

