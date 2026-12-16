// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullcontainer

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads hull container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullContainerByContainerNo returns every hull container matching the container no.
func (s *Store) FindHullContainerByContainerNo(ctx context.Context, containerNo string) ([]HullContainer, error) {
	const q = `SELECT container_no, hull_ref, quantity, contact_email, vessel_name, gross_weight_kg
		FROM qnm.hull_container WHERE container_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []HullContainer
	for rows.Next() {
		var r HullContainer
		if err := rows.Scan(&r.ContainerNo, &r.HullRef, &r.Quantity, &r.ContactEmail, &r.VesselName, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullContainerByBrokerRef returns every hull container matching the broker ref.
func (s *Store) FindHullContainerByBrokerRef(ctx context.Context, brokerRef string) ([]HullContainer, error) {
	const q = `SELECT container_no, hull_ref, quantity, contact_email, vessel_name, gross_weight_kg
		FROM qnm.hull_container WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullContainerByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []HullContainer
	for rows.Next() {
		var r HullContainer
		if err := rows.Scan(&r.ContainerNo, &r.HullRef, &r.Quantity, &r.ContactEmail, &r.VesselName, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullContainerByTreatyRef returns every hull container matching the treaty ref.
func (s *Store) FindHullContainerByTreatyRef(ctx context.Context, treatyRef string) ([]HullContainer, error) {
	const q = `SELECT container_no, hull_ref, quantity, contact_email, vessel_name, gross_weight_kg
		FROM qnm.hull_container WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullContainerByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []HullContainer
	for rows.Next() {
		var r HullContainer
		if err := rows.Scan(&r.ContainerNo, &r.HullRef, &r.Quantity, &r.ContactEmail, &r.VesselName, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

