// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargocontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea cargo container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoContainerByContainerNo returns every emea cargo container matching the container no.
func (s *Store) FindEmeaCargoContainerByContainerNo(ctx context.Context, containerNo string) ([]EmeaCargoContainer, error) {
	const q = `SELECT container_no, cargo_ref, remarks, voyage_ref, broker_ref, expiry_date
		FROM qnm.emea_cargo_container WHERE container_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoContainer
	for rows.Next() {
		var r EmeaCargoContainer
		if err := rows.Scan(&r.ContainerNo, &r.CargoRef, &r.Remarks, &r.VoyageRef, &r.BrokerRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoContainerByExpiryDate returns every emea cargo container matching the expiry date.
func (s *Store) FindEmeaCargoContainerByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaCargoContainer, error) {
	const q = `SELECT container_no, cargo_ref, remarks, voyage_ref, broker_ref, expiry_date
		FROM qnm.emea_cargo_container WHERE expiry_date = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoContainerByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoContainer
	for rows.Next() {
		var r EmeaCargoContainer
		if err := rows.Scan(&r.ContainerNo, &r.CargoRef, &r.Remarks, &r.VoyageRef, &r.BrokerRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoContainerWithinLimit loads emea cargo container when the surveyor report arrives.
func IsEmeaCargoContainerWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaCargoContainerByVoyageRef returns every emea cargo container matching the voyage ref.
func (s *Store) FindEmeaCargoContainerByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaCargoContainer, error) {
	const q = `SELECT container_no, cargo_ref, remarks, voyage_ref, broker_ref, expiry_date
		FROM qnm.emea_cargo_container WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoContainerByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoContainer
	for rows.Next() {
		var r EmeaCargoContainer
		if err := rows.Scan(&r.ContainerNo, &r.CargoRef, &r.Remarks, &r.VoyageRef, &r.BrokerRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

