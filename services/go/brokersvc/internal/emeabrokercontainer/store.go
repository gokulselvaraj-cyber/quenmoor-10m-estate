// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerContainerByContainerNo returns every emea broker container matching the container no.
func (s *Store) FindEmeaBrokerContainerByContainerNo(ctx context.Context, containerNo string) ([]EmeaBrokerContainer, error) {
	const q = `SELECT container_no, broker_ref, currency_code, voyage_ref, gross_amount, net_amount
		FROM qnm.emea_broker_container WHERE container_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerContainer
	for rows.Next() {
		var r EmeaBrokerContainer
		if err := rows.Scan(&r.ContainerNo, &r.BrokerRef, &r.CurrencyCode, &r.VoyageRef, &r.GrossAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerContainerByVoyageRef returns every emea broker container matching the voyage ref.
func (s *Store) FindEmeaBrokerContainerByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaBrokerContainer, error) {
	const q = `SELECT container_no, broker_ref, currency_code, voyage_ref, gross_amount, net_amount
		FROM qnm.emea_broker_container WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerContainerByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerContainer
	for rows.Next() {
		var r EmeaBrokerContainer
		if err := rows.Scan(&r.ContainerNo, &r.BrokerRef, &r.CurrencyCode, &r.VoyageRef, &r.GrossAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerContainerWithinLimit3 extracts emea broker container so finance can reconcile.
func IsEmeaBrokerContainerWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaBrokerContainerWithinAppetite recalculates emea broker container for the quarter-end accrual.
func IsEmeaBrokerContainerWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaBrokerContainerByContainerNo2 returns every emea broker container matching the container no.
func (s *Store) FindEmeaBrokerContainerByContainerNo2(ctx context.Context, containerNo string) ([]EmeaBrokerContainer, error) {
	const q = `SELECT container_no, broker_ref, currency_code, voyage_ref, gross_amount, net_amount
		FROM qnm.emea_broker_container WHERE container_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerContainerByContainerNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerContainer
	for rows.Next() {
		var r EmeaBrokerContainer
		if err := rows.Scan(&r.ContainerNo, &r.BrokerRef, &r.CurrencyCode, &r.VoyageRef, &r.GrossAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

