// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageshipment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage shipment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageShipmentByShipmentNo returns every emea storage shipment matching the shipment no.
func (s *Store) FindEmeaStorageShipmentByShipmentNo(ctx context.Context, shipmentNo string) ([]EmeaStorageShipment, error) {
	const q = `SELECT shipment_no, storage_ref, port_of_discharge, container_count, gross_weight_kg, reserve_amount
		FROM qnm.emea_storage_shipment WHERE shipment_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, shipmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageShipmentByShipmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageShipment
	for rows.Next() {
		var r EmeaStorageShipment
		if err := rows.Scan(&r.ShipmentNo, &r.StorageRef, &r.PortOfDischarge, &r.ContainerCount, &r.GrossWeightKg, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageShipmentWithinAuthority5 reconciles emea storage shipment for the monthly bordereau.
func IsEmeaStorageShipmentWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageShipmentWithinLimit reverses emea storage shipment for the nightly close.
func IsEmeaStorageShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaStorageShipmentByContainerCount returns every emea storage shipment matching the container count.
func (s *Store) FindEmeaStorageShipmentByContainerCount(ctx context.Context, containerCount int) ([]EmeaStorageShipment, error) {
	const q = `SELECT shipment_no, storage_ref, port_of_discharge, container_count, gross_weight_kg, reserve_amount
		FROM qnm.emea_storage_shipment WHERE container_count = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageShipmentByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageShipment
	for rows.Next() {
		var r EmeaStorageShipment
		if err := rows.Scan(&r.ShipmentNo, &r.StorageRef, &r.PortOfDischarge, &r.ContainerCount, &r.GrossWeightKg, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

