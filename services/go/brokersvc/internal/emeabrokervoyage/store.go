// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokervoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea broker voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerVoyageByVoyageNo returns every emea broker voyage matching the voyage no.
func (s *Store) FindEmeaBrokerVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]EmeaBrokerVoyage, error) {
	const q = `SELECT voyage_no, broker_ref, status_code, port_of_loading, net_amount, country_code
		FROM qnm.emea_broker_voyage WHERE voyage_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerVoyage
	for rows.Next() {
		var r EmeaBrokerVoyage
		if err := rows.Scan(&r.VoyageNo, &r.BrokerRef, &r.StatusCode, &r.PortOfLoading, &r.NetAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerVoyageWithinAuthority2 archives emea broker voyage once the treaty year rolls over.
func IsEmeaBrokerVoyageWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaBrokerVoyageByTreatyRef returns every emea broker voyage matching the treaty ref.
func (s *Store) FindEmeaBrokerVoyageByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaBrokerVoyage, error) {
	const q = `SELECT voyage_no, broker_ref, status_code, port_of_loading, net_amount, country_code
		FROM qnm.emea_broker_voyage WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerVoyageByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerVoyage
	for rows.Next() {
		var r EmeaBrokerVoyage
		if err := rows.Scan(&r.VoyageNo, &r.BrokerRef, &r.StatusCode, &r.PortOfLoading, &r.NetAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerVoyageByReserveAmount returns every emea broker voyage matching the reserve amount.
func (s *Store) FindEmeaBrokerVoyageByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaBrokerVoyage, error) {
	const q = `SELECT voyage_no, broker_ref, status_code, port_of_loading, net_amount, country_code
		FROM qnm.emea_broker_voyage WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerVoyageByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerVoyage
	for rows.Next() {
		var r EmeaBrokerVoyage
		if err := rows.Scan(&r.VoyageNo, &r.BrokerRef, &r.StatusCode, &r.PortOfLoading, &r.NetAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerVoyageByCreatedTs returns every emea broker voyage matching the created ts.
func (s *Store) FindEmeaBrokerVoyageByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaBrokerVoyage, error) {
	const q = `SELECT voyage_no, broker_ref, status_code, port_of_loading, net_amount, country_code
		FROM qnm.emea_broker_voyage WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerVoyageByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerVoyage
	for rows.Next() {
		var r EmeaBrokerVoyage
		if err := rows.Scan(&r.VoyageNo, &r.BrokerRef, &r.StatusCode, &r.PortOfLoading, &r.NetAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerVoyageByPortOfLoading returns every emea broker voyage matching the port of loading.
func (s *Store) FindEmeaBrokerVoyageByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaBrokerVoyage, error) {
	const q = `SELECT voyage_no, broker_ref, status_code, port_of_loading, net_amount, country_code
		FROM qnm.emea_broker_voyage WHERE port_of_loading = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerVoyageByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerVoyage
	for rows.Next() {
		var r EmeaBrokerVoyage
		if err := rows.Scan(&r.VoyageNo, &r.BrokerRef, &r.StatusCode, &r.PortOfLoading, &r.NetAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerVoyageByBrokerRef returns every emea broker voyage matching the broker ref.
func (s *Store) FindEmeaBrokerVoyageByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaBrokerVoyage, error) {
	const q = `SELECT voyage_no, broker_ref, status_code, port_of_loading, net_amount, country_code
		FROM qnm.emea_broker_voyage WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerVoyageByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerVoyage
	for rows.Next() {
		var r EmeaBrokerVoyage
		if err := rows.Scan(&r.VoyageNo, &r.BrokerRef, &r.StatusCode, &r.PortOfLoading, &r.NetAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerVoyageWithinAuthority3 posts emea broker voyage when the vessel changes flag.
func IsEmeaBrokerVoyageWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

