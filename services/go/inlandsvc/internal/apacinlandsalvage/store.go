// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandsalvage

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac inland salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacInlandSalvageBySalvageNo returns every apac inland salvage matching the salvage no.
func (s *Store) FindApacInlandSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]ApacInlandSalvage, error) {
	const q = `SELECT salvage_no, inland_ref, port_of_loading, status_code, port_of_discharge, remarks
		FROM qnm.apac_inland_salvage WHERE salvage_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandSalvage
	for rows.Next() {
		var r ApacInlandSalvage
		if err := rows.Scan(&r.SalvageNo, &r.InlandRef, &r.PortOfLoading, &r.StatusCode, &r.PortOfDischarge, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandSalvageByPortOfLoading returns every apac inland salvage matching the port of loading.
func (s *Store) FindApacInlandSalvageByPortOfLoading(ctx context.Context, portOfLoading string) ([]ApacInlandSalvage, error) {
	const q = `SELECT salvage_no, inland_ref, port_of_loading, status_code, port_of_discharge, remarks
		FROM qnm.apac_inland_salvage WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandSalvageByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandSalvage
	for rows.Next() {
		var r ApacInlandSalvage
		if err := rows.Scan(&r.SalvageNo, &r.InlandRef, &r.PortOfLoading, &r.StatusCode, &r.PortOfDischarge, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandSalvageByInlandRef returns every apac inland salvage matching the inland ref.
func (s *Store) FindApacInlandSalvageByInlandRef(ctx context.Context, inlandRef string) ([]ApacInlandSalvage, error) {
	const q = `SELECT salvage_no, inland_ref, port_of_loading, status_code, port_of_discharge, remarks
		FROM qnm.apac_inland_salvage WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandSalvageByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandSalvage
	for rows.Next() {
		var r ApacInlandSalvage
		if err := rows.Scan(&r.SalvageNo, &r.InlandRef, &r.PortOfLoading, &r.StatusCode, &r.PortOfDischarge, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandSalvageByPortOfLoading2 returns every apac inland salvage matching the port of loading.
func (s *Store) FindApacInlandSalvageByPortOfLoading2(ctx context.Context, portOfLoading string) ([]ApacInlandSalvage, error) {
	const q = `SELECT salvage_no, inland_ref, port_of_loading, status_code, port_of_discharge, remarks
		FROM qnm.apac_inland_salvage WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandSalvageByPortOfLoading2: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandSalvage
	for rows.Next() {
		var r ApacInlandSalvage
		if err := rows.Scan(&r.SalvageNo, &r.InlandRef, &r.PortOfLoading, &r.StatusCode, &r.PortOfDischarge, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandSalvageByTreatyRef returns every apac inland salvage matching the treaty ref.
func (s *Store) FindApacInlandSalvageByTreatyRef(ctx context.Context, treatyRef string) ([]ApacInlandSalvage, error) {
	const q = `SELECT salvage_no, inland_ref, port_of_loading, status_code, port_of_discharge, remarks
		FROM qnm.apac_inland_salvage WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandSalvageByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandSalvage
	for rows.Next() {
		var r ApacInlandSalvage
		if err := rows.Scan(&r.SalvageNo, &r.InlandRef, &r.PortOfLoading, &r.StatusCode, &r.PortOfDischarge, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandSalvageByCountryCode returns every apac inland salvage matching the country code.
func (s *Store) FindApacInlandSalvageByCountryCode(ctx context.Context, countryCode string) ([]ApacInlandSalvage, error) {
	const q = `SELECT salvage_no, inland_ref, port_of_loading, status_code, port_of_discharge, remarks
		FROM qnm.apac_inland_salvage WHERE country_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandSalvageByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandSalvage
	for rows.Next() {
		var r ApacInlandSalvage
		if err := rows.Scan(&r.SalvageNo, &r.InlandRef, &r.PortOfLoading, &r.StatusCode, &r.PortOfDischarge, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandSalvageByPortOfLoading3 returns every apac inland salvage matching the port of loading.
func (s *Store) FindApacInlandSalvageByPortOfLoading3(ctx context.Context, portOfLoading string) ([]ApacInlandSalvage, error) {
	const q = `SELECT salvage_no, inland_ref, port_of_loading, status_code, port_of_discharge, remarks
		FROM qnm.apac_inland_salvage WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandSalvageByPortOfLoading3: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandSalvage
	for rows.Next() {
		var r ApacInlandSalvage
		if err := rows.Scan(&r.SalvageNo, &r.InlandRef, &r.PortOfLoading, &r.StatusCode, &r.PortOfDischarge, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

